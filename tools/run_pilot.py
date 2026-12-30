#!/usr/bin/env python3
"""Etapa 1: compila cada pilot/cases/<endereco>.c em cada compilador e flags e compara com a ROM.

Cada caso define uma funcao chamada fn. A comparacao e byte a byte. Campos com relocacao no objeto
(alvo de jal, %hi/%lo, %gprel) sao mascarados, nos dois lados; o resto tem de ser identico.
So se imprime e grava endereco e resultado, nenhum byte do jogo.

Uso: python3 tools/run_pilot.py [-v endereco]
Saida: pilot/results/matrix.tsv
"""
import pathlib
import struct
import subprocess
import sys
import tempfile

sys.path.insert(0, str(pathlib.Path(__file__).parent))
import mwobj

ROOT = pathlib.Path(__file__).resolve().parents[1]
WIBO = ROOT / "tools/wibo"
VA = 0x100000
COMPILERS = {
    "2.3": "mwcps2-2.3-991202/mwccmips.exe",
    "2.3.3": "mwcps2-2.3.3-000906/mwccps2.exe",
    "2.4": "mwcps2-2.4-001213/mwccps2.exe",
}
FLAGS = ["-O0", "-O1", "-O2", "-O3", "-O4", "-O4,p", "-O4,s", "-opt level=4,speed,nointrinsics", "-O2,p"]


# Campo que cada relocacao MIPS preenche: R_MIPS_26 = 26 bits; HI16, LO16, GPREL16 = 16 bits
RELOC_MASK = {4: 0x03FFFFFF, 5: 0xFFFF, 6: 0xFFFF, 7: 0xFFFF}


def elf_function(path, name=b"fn"):
    """Devolve (bytes, mascara por palavra) do simbolo `name` em um objeto ELF32 little-endian."""
    d = path.read_bytes()
    shoff, = struct.unpack_from("<I", d, 32)
    shentsize, shnum = struct.unpack_from("<HH", d, 46)
    sections = [struct.unpack_from("<10I", d, shoff + i * shentsize) for i in range(shnum)]
    for s in sections:
        if s[1] != 2:  # SHT_SYMTAB
            continue
        strs = sections[s[6]]
        for off in range(s[4], s[4] + s[5], 16):
            st_name, value, size, _info, _other, shndx = struct.unpack_from("<IIIBBH", d, off)
            end = d.index(b"\0", strs[4] + st_name)
            if d[strs[4] + st_name:end] == name and shndx:
                start = sections[shndx][4] + value
                masks = {}
                for r in sections:
                    if r[1] in (4, 9) and r[7] == shndx:  # SHT_RELA ou SHT_REL desta secao
                        step = 12 if r[1] == 4 else 8
                        for ro in range(r[4], r[4] + r[5], step):
                            r_off, r_info = struct.unpack_from("<II", d, ro)
                            if value <= r_off < value + size and (r_info & 0xFF) in RELOC_MASK:
                                masks[r_off - value] = RELOC_MASK[r_info & 0xFF]
                return d[start:start + size], masks
    return None, {}


def masked(data, masks):
    words = list(struct.unpack(f"<{len(data) // 4}I", data[: len(data) & ~3]))
    for off, mask in masks.items():
        words[off // 4] &= ~mask & 0xFFFFFFFF
    return words


def compile_case(source, compiler, flags, workdir):
    (workdir / "case.c").write_bytes(source.read_bytes())
    obj = workdir / "case.o"
    obj.unlink(missing_ok=True)
    cmd = [str(WIBO), str(ROOT / "tools/compilers" / COMPILERS[compiler]), "-c", *flags.split(), "-o", "case.o", "case.c"]
    run = subprocess.run(cmd, cwd=workdir, capture_output=True, text=True, timeout=60)
    if run.returncode or not obj.exists():
        return None, {}, run.stdout + run.stderr
    return (*elf_function(obj), "")


def disasm(data, vram):
    import rabbitizer as r
    return [r.Instruction(struct.unpack_from("<I", data, i)[0], vram=vram + i, category=r.InstrCategory.R5900).disassemble()
            for i in range(0, len(data) & ~3, 4)]


def main():
    if sys.platform == "win32":
        sys.exit(mwobj.NO_COMPILER)
    rom = (ROOT / "disc/SLUS_201.74.rom").read_bytes()
    show = int(sys.argv[2], 16) if len(sys.argv) > 2 and sys.argv[1] == "-v" else None
    cases = sorted((ROOT / "pilot/cases").glob("*.c"))
    combos = [(c, f) for c in COMPILERS for f in FLAGS]
    rows, wins = [], {combo: 0 for combo in combos}
    with tempfile.TemporaryDirectory() as tmp:
        tmp = pathlib.Path(tmp)
        for case in cases:
            addr = int(case.stem, 16)
            matched = []
            for combo in combos:
                code, masks, err = compile_case(case, *combo, tmp)
                if code is None:
                    if show == addr:
                        print(combo, "ERRO", err[:600])
                    continue
                target = rom[addr - VA:addr - VA + len(code)]
                if code and masked(code, masks) == masked(target, masks):
                    matched.append(combo)
                    wins[combo] += 1
                elif show == addr and combo[1] == "-O4,p":
                    full = rom[addr - VA:addr - VA + max(len(code), 4)]
                    print(combo)
                    a, b = disasm(code, addr), disasm(full, addr)
                    for i in range(max(len(a), len(b))):
                        x, y = a[i] if i < len(a) else "", b[i] if i < len(b) else ""
                        print(f"  {'  ' if x == y else '!!'} {x:40} | {y}")
            rows.append((case.stem, matched))
            print(f"{case.stem}: {len(matched)}/{len(combos)}", " ".join(f"{c}{f}" for c, f in matched[:6]), flush=True)
    out = ROOT / "pilot/results/matrix.tsv"
    out.write_text("".join(f"{a}\t" + ",".join(f"{c} {f}" for c, f in m) + "\n" for a, m in rows))
    print(f"\ncasos: {len(rows)}; com alguma combinacao: {sum(bool(m) for _, m in rows)}")
    for combo, n in sorted(wins.items(), key=lambda kv: -kv[1]):
        print(f"{n:3}  {combo[0]:6} {combo[1]}")


if __name__ == "__main__":
    main()
