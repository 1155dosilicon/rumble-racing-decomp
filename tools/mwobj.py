"""Compila uma unidade de src/ com o MW e le o objeto: funcoes, relocacoes e verificacao exata.

O MW poe cada funcao em uma secao .text propria. Uma unidade (.c) pode ter varias funcoes, e precisa
ter quando a chamada depende da alocacao entre funcoes do mesmo arquivo (ver docs/decomp/etapa3).
Toda funcao global chama-se func_XXXXXXXX, com o endereco no nome; dados, D_XXXXXXXX.
Comentarios no fonte dao o endereco das secoes de dados da unidade:  /* @rodata 0x1E8660 */
"""
import os
import pathlib
import re
import struct
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
VA, GP = 0x100000, 0x1F16F0
WIBO = ROOT / "tools/wibo"
CC = ROOT / "tools/compilers/mwcps2-2.4-001213/mwccps2.exe"
CFLAGS = ["-c", "-O4,p", "-Iinclude", "-sdatathreshold", "4096"]
# Rotinas de runtime que o compilador chama por nome
NAMED_SYMBOLS = {"fptoui": 0x1200A8}
NAME_ADDR = re.compile(r"(?:func|D)_([0-9A-F]{8})")
R_32, R_26, R_HI16, R_LO16, R_GPREL16 = 2, 4, 5, 6, 7
NO_COMPILER = "o compilador MW 2.4 so roda aqui no Linux, com o wibo (no Windows ele exige licenca). Veja docs/decomp/etapa3"
DATA_SECTIONS = (".rodata", ".data", ".sdata", ".sbss", ".bss")


def compile_unit(source, obj):
    """Compila; devolve (ok, mensagens). Roda a partir da raiz para -Iinclude valer."""
    if sys.platform == "win32":
        return False, NO_COMPILER
    obj = pathlib.Path(obj)
    obj.parent.mkdir(parents=True, exist_ok=True)
    obj.unlink(missing_ok=True)
    rel = os.path.relpath(source, ROOT)
    res = subprocess.run([WIBO, CC, *CFLAGS, "-o", os.path.relpath(obj, ROOT), rel], cwd=ROOT, capture_output=True,
                         text=True, env={**os.environ, "MWCIncludes": "include"})
    return res.returncode == 0 and obj.exists(), res.stdout + res.stderr


class Obj:
    def __init__(self, path):
        self.path = pathlib.Path(path)
        self.d = d = self.path.read_bytes()
        self.shoff, = struct.unpack_from("<I", d, 32)
        self.shentsize, self.shnum, self.shstrndx = struct.unpack_from("<HHH", d, 46)
        self.sec = [list(struct.unpack_from("<10I", d, self.shoff + i * self.shentsize)) for i in range(self.shnum)]
        names = self.sec[self.shstrndx]
        self.names = [self._str(names[4] + s[0]) for s in self.sec]
        self.symtab = next(i for i, s in enumerate(self.sec) if s[1] == 2)
        strs = self.sec[self.sec[self.symtab][6]][4]
        self.syms = []
        s = self.sec[self.symtab]
        for off in range(s[4], s[4] + s[5], 16):
            name, value, size, info, _other, shndx = struct.unpack_from("<IIIBBH", d, off)
            self.syms.append((self._str(strs + name), value, size, info, shndx))

    def _str(self, off):
        return self.d[off:self.d.index(b"\0", off)].decode()

    def functions(self):
        """[(nome, indice da secao, tamanho)] das funcoes (STT_FUNC) deste objeto, definidas aqui."""
        return [(n, shndx, size) for n, _v, size, info, shndx in self.syms if info & 15 == 2 and shndx]

    def local_functions(self):
        return {n for n, _v, _z, info, shndx in self.syms if info & 15 == 2 and shndx and info >> 4 == 0}

    def undefined(self):
        return {n for n, _v, _s, info, shndx in self.syms[1:] if shndx == 0 and n}

    def data_sections(self):
        return {self.names[i] for i, s in enumerate(self.sec) if self.names[i] in DATA_SECTIONS and s[5]}

    def relocs(self, shndx):
        out = []
        for i, r in enumerate(self.sec):
            if r[1] == 9 and r[7] == shndx:
                for off in range(r[4], r[4] + r[5], 8):
                    where, info = struct.unpack_from("<II", self.d, off)
                    out.append((where, info & 0xFF, self.syms[info >> 8]))
        return sorted(out, key=lambda r: r[0])

    def text(self, shndx):
        s = self.sec[shndx]
        return self.d[s[4]:s[4] + s[5]]

    def write_with_named_text(self, out):
        """Renomeia cada .text de funcao para .text.<funcao>, para o linker colocar uma a uma."""
        d = bytearray(self.d)
        table = bytearray(self.d[self.sec[self.shstrndx][4]:self.sec[self.shstrndx][4] + self.sec[self.shstrndx][5]])
        for name, shndx, _size in self.functions():
            struct.pack_into("<I", d, self.shoff + shndx * self.shentsize, len(table))
            table += f".text.{name}\0".encode()
        hdr = self.shoff + self.shstrndx * self.shentsize
        struct.pack_into("<I", d, hdr + 16, len(d))
        struct.pack_into("<I", d, hdr + 20, len(table))
        d += table
        pathlib.Path(out).write_bytes(d)


def data_addresses(source_text):
    return {f".{m.group(1)}": int(m.group(2), 16) for m in re.finditer(r"/\*\s*@(rodata|data|sdata)\s+(0x[0-9A-Fa-f]+)\s*\*/", source_text)}


def symbol_address(sym, obj, placed, data_addr):
    name, value, _size, info, shndx = sym
    m = NAME_ADDR.fullmatch(name)
    if m:
        return int(m.group(1), 16)
    if name in NAMED_SYMBOLS:
        return NAMED_SYMBOLS[name]
    if shndx and shndx < len(obj.names) and obj.names[shndx] in data_addr:
        return data_addr[obj.names[shndx]] + value
    if shndx in placed:
        return placed[shndx] + value
    raise KeyError(name or f"secao {obj.names[shndx]}")


def resolved_text(obj, shndx, addr, placed, data_addr):
    """Palavras da funcao com as relocacoes aplicadas, como o linker aplicaria."""
    code = bytearray(obj.text(shndx))
    rel = obj.relocs(shndx)
    for i, (where, kind, sym) in enumerate(rel):
        w, = struct.unpack_from("<I", code, where)
        target = symbol_address(sym, obj, placed, data_addr)
        if kind == R_26:
            w = (w & 0xFC000000) | ((target + ((w & 0x3FFFFFF) << 2)) >> 2 & 0x3FFFFFF)
        elif kind == R_GPREL16:
            imm = struct.unpack("<h", struct.pack("<H", w & 0xFFFF))[0]
            w = (w & 0xFFFF0000) | ((target + imm - GP) & 0xFFFF)
        elif kind == R_LO16:
            imm = struct.unpack("<h", struct.pack("<H", w & 0xFFFF))[0]
            w = (w & 0xFFFF0000) | ((target + imm) & 0xFFFF)
        elif kind == R_HI16:
            lo = next((r for r in rel[i + 1:] if r[1] == R_LO16 and r[2] == sym), None)
            add = 0
            if lo:
                lw, = struct.unpack_from("<I", code, lo[0])
                add = struct.unpack("<h", struct.pack("<H", lw & 0xFFFF))[0]
            w = (w & 0xFFFF0000) | (((target + add + 0x8000) >> 16) & 0xFFFF)
        struct.pack_into("<I", code, where, w)
    return bytes(code)
