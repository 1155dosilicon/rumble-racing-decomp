#!/usr/bin/env python3
"""Libera todas as pistas num save do Rumble Racing. So mexe nos carros com --carros; nunca em copas, recordes nem opcoes.
Uso: liberar_pistas.py SAVE [SAIDA] [--cursor] [--carros]
Sem SAIDA, altera o proprio arquivo; guarde uma copia antes. --carros libera os 36 carros. --cursor volta a ultima pista escolhida para a True Grits.
SAVE e o arquivo BASLUS-20174RUMRAC dentro da pasta de mesmo nome do memory card (disc/mc0).

O jogo guarda uma liberacao por byte em 0x2287AE + local*2 + pista; no save, a partir de 0x86.
Locais: DA MA MP BB BL SE JT e DA de novo (DA3, DA4). A DA4 nao existe no disco e fica fechada.
"""
import struct
import sys

TAMANHO, SOMAS, PISTAS, CURSOR = 0x2544, 0x2540, 0x86, 0x17D
CARROS = 0x1A  # 36 x 3 bytes; a senha que abre tudo (0x186FC0) grava 1 em todos


def somas(dados):  # 0x18BB10
    corpo = dados[:SOMAS]
    return sum(i * v for i, v in enumerate(corpo)) & 0xFFFF, sum(corpo) & 0xFFFF


def main():
    arquivos = [a for a in sys.argv[1:] if a not in ("--cursor", "--carros")]
    if len(arquivos) not in (1, 2):
        sys.exit(__doc__)
    dados = bytearray(open(arquivos[0], "rb").read())
    if len(dados) != TAMANHO or struct.unpack_from("<H", dados)[0] != 8:
        sys.exit("nao parece um save do Rumble Racing")
    if struct.unpack_from("<HH", dados, SOMAS) != somas(dados):
        sys.exit("save corrompido: as somas nao batem")
    dados[PISTAS:PISTAS + 15] = b"\x01" * 15
    if "--carros" in sys.argv:
        dados[CARROS:CARROS + 36 * 3] = b"\x01" * (36 * 3)
    if "--cursor" in sys.argv:
        dados[CURSOR] = 0
    struct.pack_into("<HH", dados, SOMAS, *somas(dados))
    open(arquivos[-1], "wb").write(dados)
    print("15 pistas" + (" e 36 carros" if "--carros" in sys.argv else "") + " em aberto:", arquivos[-1])


main()
