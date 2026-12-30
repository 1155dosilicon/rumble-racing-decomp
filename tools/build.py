#!/usr/bin/env python3
"""Etapa 2: reconstroi o executavel a partir de C (src/) e assembly (asm/) e confere o SHA-1.

Cada funcao func_XXXXXXXX definida em src/*.c substitui a de mesmo nome no assembly do splat. Os dados e
os 108 bytes soltos do cabecalho vem do disco do proprio usuario (disc/); nada disso entra no git.

Uso: python3 tools/build.py        (rode antes: .venv/bin/python -m splat split config/rumble.yaml)
     python3 tools/build.py --asm  so o assembly, sem src/: nao precisa do compilador MW e roda no Windows
"""
import concurrent.futures
import hashlib
import os
import pathlib
import re
import struct
import subprocess
import sys

sys.path.insert(0, str(pathlib.Path(__file__).parent))
import mwobj

ROOT = pathlib.Path(__file__).resolve().parents[1]
BIN = str(ROOT / "tools/binutils/mips-ps2-decompals-")
VA, DATA_START = 0x100000, 0x1D8000
ROM_SIZE, BSS_SIZE = 0xEEF80, 0x5C080
SHA1_ROM = "2f9c232f9825155dc68fc39323a8c51ae43ef7dc"
SHA1_ELF = "877be26612f103fb7b9a42ec9329753c3f23921b"
OUT = ROOT / "build"


def run(*cmd, **kw):
    res = subprocess.run([str(c) for c in cmd], cwd=ROOT, capture_output=True, text=True, **kw)
    if res.returncode:
        sys.exit(f"falhou: {' '.join(map(str, cmd))}\n{res.stdout}{res.stderr}")
    return res.stdout


def split_asm(replaced):
    """Separa asm/main_text.s em trechos entre as funcoes substituidas. Devolve [(endereco, .s)]."""
    head, blocks, current = [], [], None
    for line in (ROOT / "asm/main_text.s").read_text().splitlines(keepends=True):
        m = re.match(r"nonmatching (\S+?)(,|\s)", line)
        if m:
            current = [m.group(1), []]
            blocks.append(current)
        (current[1] if current else head).append(line)
    chunks, pending, start, found = [], [], VA, set()
    for name, lines in blocks:
        if name in replaced:
            found.add(name)
            if pending:
                chunks.append((start, pending))
            pending, start = [], None
            continue
        if start is None:
            start = int(re.search(r"/\* [0-9A-F]+ ([0-9A-F]{8}) ", "".join(lines)).group(1), 16)
        pending += lines
    if pending:
        chunks.append((start, pending))
    missing = set(replaced) - found
    if missing:
        sys.exit(f"sem funcao correspondente no assembly: {sorted(missing)}")
    (OUT / "asm").mkdir(parents=True, exist_ok=True)
    result = []
    for index, (addr, lines) in enumerate(chunks):
        path = OUT / f"asm/chunk_{index:04}.s"
        path.write_text("".join(head) + "".join(lines))
        result.append((addr, path))
    return result


def compile_c(source):
    """Compila a unidade e devolve o objeto com cada funcao em secao propria."""
    raw = OUT / "src" / (source.stem + ".raw.o")
    obj = OUT / "src" / (source.stem + ".o")
    if not (obj.exists() and obj.stat().st_mtime > source.stat().st_mtime):
        ok, msg = mwobj.compile_unit(source, raw)
        if not ok:
            sys.exit(f"{source.name}: nao compilou\n{msg}")
        mwobj.Obj(raw).write_with_named_text(obj)
    return obj


def assemble(path):
    obj = path.with_suffix(".s.o")
    run(BIN + "as", "-EL", "-march=r5900", "-mabi=eabi", "-G0", "--no-pad-sections", "-Iinclude", "-o", obj, path)
    return obj


def link(chunks, c_objs):
    """Cada objeto vai no seu endereco. O espaco entre eles e preenchido com zero, que e o padding do jogo."""
    (OUT / "assets").mkdir(exist_ok=True)
    data_s = OUT / "assets/main_data.s"
    data_s.write_text('.section .data, "wa"\n.incbin "disc/main_data.bin"\n')
    (ROOT / "disc/main_data.bin").write_bytes((ROOT / "disc/SLUS_201.74.rom").read_bytes()[DATA_START - VA:])
    run(BIN + "as", "-EL", "-march=r5900", "-mabi=eabi", "-o", OUT / "assets/main_data.o", data_s)

    placed = sorted((addr, f"{obj.relative_to(ROOT).as_posix()}(.text)") for addr, obj in chunks)
    undefined, overlays = set(), ""
    defined, local_funcs = set(), set()
    for source, obj_path in c_objs:
        obj = mwobj.Obj(obj_path)
        for name, _shndx, _size in obj.functions():
            addr = int(mwobj.NAME_ADDR.fullmatch(name).group(1), 16)
            placed.append((addr, f"{obj_path.relative_to(ROOT).as_posix()}(.text.{name})"))
            defined.add(name)
            if name in obj.local_functions():
                local_funcs.add(name)
        undefined |= obj.undefined()
        data_addr = mwobj.data_addresses(source.read_text())
        for section in obj.data_sections():
            if section not in data_addr:
                sys.exit(f"{source.name}: secao {section} sem endereco")
            # Os bytes compilados caem sobre os do disco; se forem outros, o SHA-1 acusa
            overlays += (f"    .ov{len(overlays)} {data_addr[section]:#x} : AT({data_addr[section] - VA:#x})\n"
                         f"    {{ {obj_path.relative_to(ROOT).as_posix()}({section}) }}\n")
    placed.sort()
    body = "".join(f"        . = {addr - VA:#x};\n        {what};\n" for addr, what in placed)
    # Funcao static em C continua visivel para o assembly que ainda a chama
    provide = "".join(f"PROVIDE({n} = {int(mwobj.NAME_ADDR.fullmatch(n).group(1), 16):#x});\n" for n in sorted(local_funcs))
    for name in sorted(undefined - defined):
        m = mwobj.NAME_ADDR.fullmatch(name)
        if not m and name not in mwobj.NAMED_SYMBOLS:
            sys.exit(f"simbolo sem endereco: {name}")
        provide += f"PROVIDE({name} = {mwobj.NAMED_SYMBOLS[name] if not m else int(m.group(1), 16):#x});\n"
    script = OUT / "rumble.ld"
    script.write_text(f"""_gp = 0x1F16F0;
{provide}SECTIONS
{{
    .main {VA:#x} : AT(0)
    {{
        FILL(0x00000000);
{body}        . = {DATA_START - VA:#x};
        build/assets/main_data.o(.data);
    }}
{overlays}    /DISCARD/ : {{ *(*) }}
}}
""")
    elf = OUT / "rumble.elf"
    run(BIN + "ld", "-EL", "-T", script, "-T", "build/undefined_syms_auto.txt", "-T", "build/undefined_funcs_auto.txt",
        "--no-check-sections", "-o", elf)
    rom = OUT / "rumble.rom"
    run(BIN + "objcopy", "-O", "binary", elf, rom)
    return rom.read_bytes()


def make_elf(rom):
    """Monta o ELF do disco: cabecalhos e tabelas vem daqui; so a sobra 0x94-0xFF vem do disco."""
    shstr = b"\0.shstrtab\0.strtab\0.symtab\0.comment\0.reginfo\0"
    comment = b"MW MIPS C Compiler (2.4.1.01)\0PlayStation2\0"
    reginfo = struct.pack("<IIIIII", 0xF7FFFFFE, 0, 0xFFFFFFFF, 0, 0, 0x1F16F0)
    shoff = 0x0EF100
    ehdr = b"\x7fELF\1\1\1" + bytes(9) + struct.pack(
        "<HHIIIIIHHHHHH", 2, 8, 1, 0x100008, 0x34, shoff, 0x20924000, 0x34, 0x20, 3, 0x28, 9, 1)
    ph = [(1, 0xA0, VA, VA, 0, 0, 6, 0x10), (1, 0x100, VA, VA, ROM_SIZE, ROM_SIZE + BSS_SIZE, 7, 0x80),
          (1, 0xEF080, 0x24B000, 0x24B000, 0x10, 0x10, 6, 0x80)]
    phdrs = b"".join(struct.pack("<8I", *p) for p in ph)
    head = ehdr + phdrs
    gap = (ROOT / "disc/SLUS_201.74").read_bytes()[len(head):0x100]
    tail = bytes(0x10) + shstr + comment + b"\0" * 0 + reginfo
    sh = [(0, 0, 0, 0, 0, 0, 0, 0, 0, 0), (1, 3, 0, 0, 0xEF090, len(shstr), 0, 0, 1, 1), (0xB, 3, 0, 0, 0, 0, 0, 0, 1, 1),
          (0x13, 2, 0, 0, 0, 0, 2, 0, 1, 0x10), (0, 1, 3, VA, 0xA0, 0, 0, 0, 0x10, 1),
          (0, 1, 7, VA, 0x100, ROM_SIZE, 0, 0, 0x80, 1), (0, 1, 3, 0x24B000, 0xEF080, 0x10, 0, 0, 0x80, 1),
          (0x1B, 1, 0, 0, 0xEF0BD, len(comment), 0, 0, 1, 1), (0x24, 0x70000006, 0, 0, 0xEF0E8, 0x18, 0, 0, 4, 1)]
    return head + gap + rom + tail + b"".join(struct.pack("<10I", *s) for s in sh)


def main():
    sources = [] if "--asm" in sys.argv else sorted((ROOT / "src").glob("*.c"))
    (OUT / "src").mkdir(parents=True, exist_ok=True)
    with concurrent.futures.ThreadPoolExecutor() as pool:
        objs = list(pool.map(compile_c, sources))
        c_objs = list(zip(sources, objs))
        replaced = {n for _, o in c_objs for n, _s, _z in mwobj.Obj(o).functions()}
        for stale in (OUT / "asm").glob("chunk_*"):
            stale.unlink()
        chunks = split_asm(replaced)
        asm_objs = [(a, o) for (a, _), o in zip(chunks, pool.map(assemble, [p for _, p in chunks]))]
    rom = link(asm_objs, c_objs)
    elf = make_elf(rom)
    (OUT / "SLUS_201.74").write_bytes(elf)
    rom_sha, elf_sha = hashlib.sha1(rom).hexdigest(), hashlib.sha1(elf).hexdigest()
    print(f"unidades em C: {len(c_objs)}; funcoes em C: {len(replaced)}; trechos de assembly: {len(asm_objs)}")
    print(f"ROM {rom_sha} {'IGUAL' if rom_sha == SHA1_ROM else 'DIFERENTE'}")
    print(f"ELF {elf_sha} {'IGUAL' if elf_sha == SHA1_ELF else 'DIFERENTE'}")
    if rom_sha != SHA1_ROM or elf_sha != SHA1_ELF:
        original = (ROOT / "disc/SLUS_201.74.rom").read_bytes()
        diffs = [i for i in range(0, min(len(rom), len(original)), 4) if rom[i:i + 4] != original[i:i + 4]]
        print(f"tamanho {len(rom)} / {len(original)}; palavras diferentes {len(diffs)}:", [hex(VA + i) for i in diffs[:20]])
        sys.exit(1)


if __name__ == "__main__":
    main()
