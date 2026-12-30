#!/usr/bin/env python3
"""Calcula o progresso a partir de src/. Com --write, grava progresso/PROGRESSO.txt (troca atomica).

Tudo aqui sai do disco: src/ e progresso/. Por isso o trabalho sobrevive se a cota acabar.
"""
import collections
import os
import pathlib
import re
import sys
import time

ROOT = pathlib.Path(__file__).resolve().parents[1]
GAME_START = 0x1201F0  # antes: SDK e bibliotecas; nao entram em C (a etapa 5 os substitui)


def done_functions():
    names = set()
    for path in (ROOT / "src").glob("*.c"):
        names |= set(re.findall(r"\b(func_[0-9A-F]{8})\s*\([^;{}]*\)\s*\{", path.read_text()))
    return names


def main():
    done = done_functions()
    rows = [l.split("\t") for l in (ROOT / "build/functions_classified.tsv").read_text().splitlines()[1:]]
    ranges = [l.split("\t") for l in (ROOT / "progresso/faixas.tsv").read_text().splitlines()[1:]]
    total, inc = collections.Counter(), collections.Counter()
    per = {r[0]: [0, 0, 0, 0] for r in ranges}
    for addr, name, n, _origin in rows:
        a, n = int(addr, 16), int(n)
        side = "jogo" if a >= GAME_START else "SDK"
        total[side, "f"] += 1
        total[side, "i"] += n
        if name in done:
            inc[side, "f"] += 1
            inc[side, "i"] += n
        for r in ranges:
            if int(r[1], 16) <= a < int(r[2], 16):
                p = per[r[0]]
                p[0] += 1
                p[1] += n
                if name in done:
                    p[2] += 1
                    p[3] += n
                break
    pct = lambda a, b: 100 * a / b if b else 0
    out = ["PROGRESSO DA DECOMPILACAO (gerado por tools/progress.py; nao editar)", time.strftime("Atualizado: %F %T"), "",
           f"Jogo: {inc['jogo', 'f']} de {total['jogo', 'f']} funcoes, {inc['jogo', 'i']} de {total['jogo', 'i']} instrucoes "
           f"({pct(inc['jogo', 'i'], total['jogo', 'i']):.1f}%)", "",
           "COMO RETOMAR", "1. Leia docs/decomp/etapa3_decompilacao.txt.",
           "2. Veja a tabela abaixo; o trabalho inacabado esta em pilot/wip/<FAIXA>/ e progresso/notas_<FAIXA>.txt.",
           "3. Confira tudo: .venv/bin/python tools/build.py (tem de dar IGUAL duas vezes).", "",
           "FAIXA  INICIO    FIM        ESTADO      FUNCOES         INSTRUCOES",]
    for r in ranges:
        p = per[r[0]]
        out.append(f"{r[0]:6} {r[1]:9} {r[2]:10} {r[3]:11} {p[2]:4}/{p[0]:<5} {p[3]:7}/{p[1]:<7} {pct(p[3], p[1]):5.1f}%")
    wip = sorted(p.relative_to(ROOT).as_posix() for p in (ROOT / "pilot/wip").rglob("*.c"))
    out += ["", f"EM ABERTO: {len(wip)} arquivos em pilot/wip"]
    log = ROOT / "progresso/casadas.log"
    if log.exists():
        lines = log.read_text().splitlines()
        out += ["", f"ULTIMAS UNIDADES CASADAS (total {len(lines)}; lista em progresso/casadas.log)"] + lines[-10:]
    text = "\n".join(out) + "\n"
    if "--write" in sys.argv:
        tmp = ROOT / f"progresso/PROGRESSO.txt.{os.getpid()}"
        tmp.write_text(text)
        tmp.replace(ROOT / "progresso/PROGRESSO.txt")
    else:
        print(text)


if __name__ == "__main__":
    main()
