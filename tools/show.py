#!/usr/bin/env python3
"""Mostra uma funcao: assembly, pseudocodigo do Ghidra, quem chama e dicas para o C.

Uso: python3 tools/show.py 0x1237b0       (ou func_001237B0)
     python3 tools/show.py --list F03     funcoes da faixa, com tamanho e estado
"""
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
REG = r"\$(?:a[0-3]|t[0-9]|v1)\b"


def blocks():
    out, cur = {}, None
    for line in (ROOT / "asm/main_text.s").read_text().splitlines():
        m = re.match(r"nonmatching (\S+?)(?:,|\s|$)", line)
        if m:
            cur = m.group(1)
            out[cur] = []
        elif cur:
            out[cur].append(line)
    return out


def done_functions():
    names = set()
    for path in (ROOT / "src").glob("*.c"):
        names |= set(re.findall(r"\b(func_[0-9A-F]{8})\s*\([^;{}]*\)\s*\{", path.read_text()))
    return names


def clean(line):
    line = re.sub(r"/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]{8} \*/", r"\1", line)
    return line.rstrip()


def show(name, all_blocks):
    addr = int(name[5:], 16)
    print(f"=== {name}\n--- assembly (referencia)")
    body = [clean(l) for l in all_blocks[name] if l.strip() and not l.startswith(("glabel", "endlabel"))]
    print("\n".join(body))
    pseudo = ROOT / f"build/ghidra_r5900/{addr:#x}.c"
    if pseudo.exists():
        print("--- pseudocodigo Ghidra R5900 (so para ler a logica; os nomes e tipos sao do Ghidra)")
    else:
        pseudo = ROOT / f"build/ghidra/functions/{addr:#x}.c"
        print("--- pseudocodigo Ghidra MIPS32 (so para ler a logica: erra 64/128 bits, MMI, float e EABI)")
    print("\n".join(l for l in pseudo.read_text().splitlines() if not l.startswith("//")) if pseudo.exists() else "(sem pseudocodigo)")
    callers = [n for n, ls in all_blocks.items() if n != name and any(re.search(rf"\b{name}\b", l) for l in ls)]
    print("--- referenciada por:", ", ".join(callers[:20]) or "ninguem no assembly (ponteiro?)", f"({len(callers)})")
    code = [l for l in body if re.match(r"\s*[0-9A-F]{8}\s", l)]
    hints = []
    for i, line in enumerate(code):
        m = re.search(r"\bjal\s+(\S+)", line)
        if m and i + 2 < len(code):
            after = code[i + 2].split(None, 2)
            if len(after) == 3 and "," in after[2]:
                sources = after[2].split(",", 1)[1] if not after[1].startswith(("s", "b")) else after[2]
                if re.search(REG, sources):
                    hints.append(m.group(1))
    if hints:
        print("--- DICA: registrador temporario vivo apos jal de:", ", ".join(sorted(set(hints))),
              "\n    a funcao chamada deve ser static e estar definida antes, no mesmo arquivo")


def main():
    all_blocks = blocks()
    if sys.argv[1] == "--list":
        rows = [l.split("\t") for l in (ROOT / "progresso/faixas.tsv").read_text().splitlines()[1:]]
        row = next(r for r in rows if r[0] == sys.argv[2])
        start, end = int(row[1], 16), int(row[2], 16)
        done = done_functions()
        for line in (ROOT / "build/functions_classified.tsv").read_text().splitlines()[1:]:
            a, name, n, origin = line.split("\t")
            if start <= int(a, 16) < end:
                print(f"{'OK ' if name in done else '   '} {a} {name} {n:>5} {origin}")
        return
    name = sys.argv[1]
    if not name.startswith("func_"):
        name = f"func_{int(name, 16):08X}"
    show(name, all_blocks)


if __name__ == "__main__":
    main()
