#!/usr/bin/env python3
"""Gera build/analysis/rumble_analysis.elf: copia do executavel so para Ghidra e REA. Nao e o jogo.

O REA so aceita MIPS32 no R5900 (o Ghidra direto le o R5900: ver docs/decomp/etapa3). Aqui, instrucoes de 64 bits e MMI sao
invalidas e cortam o pseudocodigo. Nesta copia, na mesma posicao e mesmo numero de instrucoes:
  e_flags vira MIPS32;
  paddub rd, rs, $zero (move do MW) vira or rd, rs, $zero;
  operacoes de 64 bits viram as de 32 (daddu > addu, dsll32 > sll, ...); lq/ld > lw; sq/sd > sw;
  as demais MMI viram or rd, rs, rt: o fluxo de dados continua visivel, A OPERACAO NAO.
O pseudocodigo serve para ler a logica. Valores de 64 e 128 bits, deslocamentos dsll32 (somam 32) e
tudo que for MMI estao errados nele: a autoridade e asm/main_text.s.
"""
import collections
import pathlib
import struct

ROOT = pathlib.Path(__file__).resolve().parents[1]
TEXT_START, TEXT_END = 0x100, 0x100 + 0xD8000
FLAGS_MIPS32 = 0x50000000
MMI = 0x1C
OPCODES = {0x1E: 0x23, 0x37: 0x23, 0x1F: 0x2B, 0x3F: 0x2B,  # lq, ld > lw; sq, sd > sw
           0x19: 0x09, 0x18: 0x08,                          # daddiu, daddi > addiu, addi
           0x1A: 0x22, 0x1B: 0x26, 0x2C: 0x2A, 0x2D: 0x2E}  # ldl, ldr > lwl, lwr; sdl, sdr > swl, swr
SPECIAL = {0x2D: 0x21, 0x2C: 0x20, 0x2F: 0x23, 0x2E: 0x22,  # daddu, dadd, dsubu, dsub
           0x14: 0x04, 0x16: 0x06, 0x17: 0x07,              # dsllv, dsrlv, dsrav
           0x38: 0x00, 0x3A: 0x02, 0x3B: 0x03,              # dsll, dsrl, dsra
           0x3C: 0x00, 0x3E: 0x02, 0x3F: 0x03}              # dsll32, dsrl32, dsra32
RS, RT, RD = 21, 16, 11


def patch(w, counts):
    op = w >> 26
    field = lambda shift: (w >> shift) & 31
    if op == MMI:
        if w & 0x7FF == 0x628 and field(RT) == 0:  # paddub rd, rs, $zero
            counts["move"] += 1
        else:
            counts["mmi"] += 1
        return (field(RS) << RS) | (field(RT) << RT) | (field(RD) << RD) | 0x25
    if op in OPCODES:
        counts["memoria e imediato"] += 1
        return (OPCODES[op] << 26) | (w & 0x03FFFFFF)
    if op == 0 and w & 0x3F in SPECIAL:
        counts["64 bits"] += 1
        return (w & ~0x3F) | SPECIAL[w & 0x3F]
    return w


def main():
    d = bytearray((ROOT / "disc/SLUS_201.74").read_bytes())
    struct.pack_into("<I", d, 0x24, FLAGS_MIPS32)
    counts = collections.Counter()
    for i in range(TEXT_START, TEXT_END, 4):
        w, = struct.unpack_from("<I", d, i)
        struct.pack_into("<I", d, i, patch(w, counts))
    out = ROOT / "build/analysis/rumble_analysis.elf"
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_bytes(d)
    print(out, dict(counts))


if __name__ == "__main__":
    main()
