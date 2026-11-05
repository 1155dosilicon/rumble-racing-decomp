#!/usr/bin/env python3
"""Lista funcoes provaveis do executavel e separa candidatas pequenas para o piloto.

Heuristica sem disassembler externo: inicios de funcao = alvos de `jal` dentro do codigo; o fim
e o primeiro `jr ra` + delay slot antes do proximo inicio. Serve para escolher casos de teste,
nao como mapa definitivo: funcoes so chamadas por ponteiro ficam de fora.

Uso: python3 tools/list_functions.py
Saida: build/functions.tsv (todas) e pilot/candidates.tsv (pequenas, sem chamadas nem dados globais).
Os arquivos so tem enderecos e contagens, nenhum byte do jogo.
"""
import collections
import pathlib
import struct

ROOT = pathlib.Path(__file__).resolve().parents[1]
ROM = ROOT / "disc/SLUS_201.74.rom"
VA, CODE_END = 0x100000, 0x1D8000  # fim do codigo medido pela densidade de `jr ra`
JR_RA = 0x03E00008
ABSOLUTE_OPS = {0x0F}  # lui: endereco ou constante de 32 bits
GP = 28


def main():
    rom = ROM.read_bytes()
    words = [struct.unpack_from("<I", rom, i)[0] for i in range(0, len(rom) & ~3, 4)]
    code = words[: (CODE_END - VA) // 4]

    starts = {(w & 0x3FFFFFF) << 2 for w in code if w >> 26 == 3}
    starts = sorted(t for t in starts if VA <= t < CODE_END)

    rows = []
    for index, start in enumerate(starts):
        limit = starts[index + 1] if index + 1 < len(starts) else CODE_END
        first = (start - VA) // 4
        last = (limit - VA) // 4
        end = None
        for i in range(first, last):
            if code[i] == JR_RA:
                end = i + 2  # inclui o delay slot
                break
        complete = end is not None and all(w == 0 for w in code[end:last])  # so padding depois do retorno
        body = code[first:end if end else last]
        has_call = any(w >> 26 in (2, 3) or (w >> 26 == 0 and w & 0x3F == 9) for w in body)
        has_abs = any(w >> 26 in ABSOLUTE_OPS for w in body)
        has_gp = any((w >> 21) & 31 == GP and w >> 26 not in (0, 0x11, 0x12) for w in body)
        has_float = any(w >> 26 in (0x11, 0x31, 0x39) for w in body)
        has_vu = any(w >> 26 in (0x12, 0x36, 0x3E) for w in body)
        rows.append((start, len(body), complete, has_call, has_abs, has_gp, has_float, has_vu))

    out = ROOT / "build/functions.tsv"
    out.parent.mkdir(exist_ok=True)
    header = "addr\tinsns\tcomplete\tcall\tlui\tgp\tfloat\tvu\n"
    fmt = lambda r: f"{r[0]:#x}\t{r[1]}\t" + "\t".join(str(int(x)) for x in r[2:]) + "\n"
    out.write_text(header + "".join(map(fmt, rows)))

    candidates = [r for r in rows if r[2] and not r[3] and not r[4] and not r[5] and not r[7] and 3 <= r[1] <= 40]
    candidates.sort(key=lambda r: (r[1], r[0]))
    (ROOT / "pilot/candidates.tsv").write_text(header + "".join(map(fmt, candidates)))

    sizes = collections.Counter("ate 10" if r[1] <= 10 else "11-50" if r[1] <= 50 else "51-200" if r[1] <= 200 else "201+" for r in rows)
    print(f"funcoes achadas por jal: {len(rows)}; com fim claro: {sum(r[2] for r in rows)}")
    print("por tamanho (instrucoes):", dict(sizes))
    print(f"com float: {sum(r[6] for r in rows)}; com VU0: {sum(r[7] for r in rows)}")
    print(f"candidatas ao piloto: {len(candidates)}; com float: {sum(r[6] for r in candidates)}")


if __name__ == "__main__":
    main()
