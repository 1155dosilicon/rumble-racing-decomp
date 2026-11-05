#!/usr/bin/env python3
"""Compara com a ROM cada funcao de uma unidade, com as relocacoes resolvidas pelos nomes. Sem mascara.

Uso: .venv/bin/python tools/match.py [-q] arquivo.c ...     mostra as diferencas
     .venv/bin/python tools/match.py --promote arquivo.c    se tudo bater, move para src/ e registra
Sai com 0 so quando todas as funcoes do arquivo sao iguais. Seguro para varios agentes ao mesmo tempo.
"""
import pathlib
import shutil
import sys
import tempfile
import time

sys.path.insert(0, str(pathlib.Path(__file__).parent))
import mwobj
import rabbitizer as rz
import struct
import subprocess

ROM = (mwobj.ROOT / "disc/SLUS_201.74.rom").read_bytes()
LOG = mwobj.ROOT / "progresso/casadas.log"


def disasm(data, vram):
    return [rz.Instruction(struct.unpack_from("<I", data, i)[0], vram=vram + i, category=rz.InstrCategory.R5900).disassemble()
            for i in range(0, len(data) & ~3, 4)]


def check(source, quiet):
    """Devolve (todas iguais, funcoes, instrucoes)."""
    source = pathlib.Path(source).resolve()
    with tempfile.TemporaryDirectory() as tmp:
        obj_path = pathlib.Path(tmp) / "u.o"
        ok, msg = mwobj.compile_unit(source, obj_path)
        if not ok:
            print(f"{source.name}: ERRO DE COMPILACAO\n{msg[-1500:]}")
            return False, [], 0
        obj = mwobj.Obj(obj_path)
    data_addr = mwobj.data_addresses(source.read_text())
    funcs = obj.functions()
    if not funcs:
        print(f"{source.name}: nenhuma funcao")
        return False, [], 0
    missing = [s for s in obj.data_sections() if s not in data_addr]
    placed, good = {}, True
    for name, shndx, _size in funcs:
        m = mwobj.NAME_ADDR.fullmatch(name)
        if not m:
            print(f"{name}: funcao emitida sem endereco no nome. Chame-a func_XXXXXXXX ou, se e so inline, troque static por inline")
            return False, [], 0
        placed[shndx] = int(m.group(1), 16)
    if missing:
        print(f"{source.name}: secoes de dados sem endereco: {missing}. Use extern D_XXXXXXXX ou /* @rodata 0x... */")
        good = False
    instructions = 0
    for name, shndx, size in funcs:
        addr = placed[shndx]
        try:
            code = mwobj.resolved_text(obj, shndx, addr, placed, data_addr)
        except KeyError as e:
            print(f"{name}: simbolo sem endereco: {e}. Use func_XXXXXXXX ou D_XXXXXXXX com o endereco real")
            good = False
            continue
        target = ROM[addr - mwobj.VA:addr - mwobj.VA + len(code)]
        instructions += len(code) // 4
        if code == target:
            if not quiet:
                print(f"{name}: IGUAL ({len(code) // 4} instrucoes)")
            continue
        good = False
        a, b = disasm(code, addr), disasm(target, addr)
        diff = [i for i in range(len(a)) if code[i * 4:i * 4 + 4] != target[i * 4:i * 4 + 4]]
        print(f"{name}: {len(diff)}/{len(a)} diferentes")
        for i in range(len(a)):
            near = any(abs(i - j) <= 2 for j in diff)
            if near:
                print(f"  {addr + i * 4:x} {'!!' if i in diff else '  '} {a[i]:42} | {b[i]}")
    return good, [n for n, _s, _z in funcs], instructions


def main():
    args = sys.argv[1:]
    promote = "--promote" in args
    quiet = "-q" in args
    files = [a for a in args if not a.startswith("-")]
    failed = 0
    for path in files:
        good, names, count = check(path, quiet)
        if not good:
            failed += 1
            continue
        if promote:
            dest = mwobj.ROOT / "src" / pathlib.Path(path).name
            if pathlib.Path(path).resolve() != dest:
                shutil.move(path, dest)
            LOG.parent.mkdir(exist_ok=True)
            with LOG.open("a") as f:
                f.write(f"{time.strftime('%F %T')}\t{dest.name}\t{count} instrucoes\t{','.join(names)}\n")
            print(f"PROMOVIDO: {dest.name}")
            subprocess.run([sys.executable, str(mwobj.ROOT / "tools/progress.py"), "--write"], check=False, stdout=subprocess.DEVNULL)
    sys.exit(1 if failed else 0)


if __name__ == "__main__":
    main()
