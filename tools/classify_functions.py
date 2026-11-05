#!/usr/bin/env python3
"""Classifica cada funcao do assembly do splat pela marca do compilador. Nao ha bytes do jogo na saida.

  mw       salva $ra com sq, ou move registrador com paddub (marcas do Metrowerks, ver etapa 1)
  gcc      salva $ra com sd, ou move com daddu, sem marca MW
  asm      o splat marcou como escrita a mao, ou so tem marcas de SDK de baixo nivel (syscall, cop0)
  folha    pequena demais ou sem marca: a origem fica decidida pela vizinhanca, depois de tudo
Saida: build/functions_classified.tsv  (addr, nome, instrucoes, origem)
"""
import collections
import pathlib
import re

ROOT = pathlib.Path(__file__).resolve().parents[1]
INSN = re.compile(r"/\* [0-9A-F]+ ([0-9A-F]{8}) ([0-9A-F]{8}) \*/\s+(\S+)(.*)")


def main():
    funcs, cur, hand = [], None, False
    for line in (ROOT / "asm/main_text.s").read_text().splitlines():
        if "Handwritten function" in line:
            hand = True
        m = re.match(r"nonmatching (\S+?)(,|\s|$)", line)
        if m:
            cur = {"name": m.group(1), "addr": None, "n": 0, "ops": collections.Counter(), "hand": hand}
            hand = False
            funcs.append(cur)
            continue
        m = INSN.search(line)
        if m and cur is not None:
            cur["addr"] = cur["addr"] or int(m.group(1), 16)
            cur["n"] += 1
            op, rest = m.group(3), m.group(4)
            cur["ops"][op] += 1
            if op == "sq" and "$ra" in rest:
                cur["ops"]["SQRA"] += 1
            if op == "sd" and "$ra" in rest:
                cur["ops"]["SDRA"] += 1
            if op == "daddu" and "$zero" in rest:
                cur["ops"]["DMOVE"] += 1
            if op == "paddub" and "$zero" in rest:
                cur["ops"]["PMOVE"] += 1

    def origin(f):
        o = f["ops"]
        if f["hand"] or o["syscall"] or o["eret"] or o["mfc0"] or o["mtc0"]:
            return "asm"
        mw, gcc = o["SQRA"] + o["PMOVE"], o["SDRA"] + o["DMOVE"]
        if mw and not gcc:
            return "mw"
        if gcc and not mw:
            return "gcc"
        return "misto" if mw else "folha"

    rows = [(f["addr"], f["name"], f["n"], origin(f)) for f in funcs if f["addr"]]
    (ROOT / "build/functions_classified.tsv").write_text(
        "addr\tnome\tinstrucoes\torigem\n" + "".join(f"{a:#x}\t{n}\t{c}\t{o}\n" for a, n, c, o in rows))
    tot = collections.Counter(), collections.Counter()
    for _, _, c, o in rows:
        tot[0][o] += 1
        tot[1][o] += c
    for o in tot[0]:
        print(f"{o:6} {tot[0][o]:5} funcoes {tot[1][o]:7} instrucoes")
    # faixas contiguas de mesma origem, ignorando folhas
    print("\nfaixas:")
    run = None
    for a, _, c, o in rows:
        if o == "folha":
            continue
        if run and run[0] == o:
            run[2] = a
            run[3] += 1
            continue
        if run and run[3] >= 3:
            print(f"  {run[1]:#x}-{run[2]:#x} {run[0]} ({run[3]})")
        run = [o, a, a, 1]
    if run:
        print(f"  {run[1]:#x}-{run[2]:#x} {run[0]} ({run[3]})")


if __name__ == "__main__":
    main()
