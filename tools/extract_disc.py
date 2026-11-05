#!/usr/bin/env python3
"""Extrai o executavel e os arquivos de boot de uma imagem BIN (somente leitura).

Uso: python3 tools/extract_disc.py "/caminho/Rumble Racing (USA).bin"
Saida em disc/ (fora do git): SYSTEM.CNF, SLUS_201.74, MODULES/*.IRX, file_list.txt
e SLUS_201.74.rom, a imagem plana carregada em 0x100000.
"""
import hashlib
import pathlib
import struct
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
OUT = ROOT / "disc"
SECTOR, DATA_OFFSET = 2352, 24  # MODE2/2352, conforme o .cue


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    img = open(sys.argv[1], "rb")

    def read(lba, size):
        out = bytearray()
        while size > 0:
            img.seek(lba * SECTOR + DATA_OFFSET)
            chunk = img.read(min(2048, size))
            if not chunk:
                raise SystemExit(f"fim inesperado da imagem no setor {lba}")
            out += chunk
            size -= len(chunk)
            lba += 1
        return bytes(out)

    pvd = read(16, 2048)
    if pvd[1:6] != b"CD001":
        sys.exit("a imagem nao e ISO9660 em MODE2/2352")

    files = []

    def walk(lba, length, prefix):
        data = read(lba, length)
        pos = 0
        while pos < len(data):
            size = data[pos]
            if size == 0:
                pos = (pos // 2048 + 1) * 2048
                continue
            extent, length_ = struct.unpack_from("<I", data, pos + 2)[0], struct.unpack_from("<I", data, pos + 10)[0]
            flags, name_len = data[pos + 25], data[pos + 32]
            name = data[pos + 33:pos + 33 + name_len]
            pos += size
            if name in (b"\0", b"\1"):
                continue
            name = name.decode("ascii").split(";")[0]
            if flags & 2:
                walk(extent, length_, prefix + name + "/")
            else:
                files.append((prefix + name, extent, length_))

    root = pvd[156:190]
    walk(struct.unpack_from("<I", root, 2)[0], struct.unpack_from("<I", root, 10)[0], "")
    files.sort(key=lambda f: f[1])

    OUT.mkdir(exist_ok=True)
    (OUT / "file_list.txt").write_text("".join(f"{lba}\t{size}\t{name}\n" for name, lba, size in files))
    for name, lba, size in files:
        if name in ("SYSTEM.CNF", "SLUS_201.74") or name.endswith(".IRX"):
            path = OUT / name
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_bytes(read(lba, size))

    elf = (OUT / "SLUS_201.74").read_bytes()
    if elf[:4] != b"\x7fELF":
        sys.exit("SLUS_201.74 nao e um ELF")
    phoff = struct.unpack_from("<I", elf, 28)[0]
    phentsize, phnum = struct.unpack_from("<HH", elf, 42)
    segments = [struct.unpack_from("<8I", elf, phoff + i * phentsize) for i in range(phnum)]
    main_seg = max((s for s in segments if s[0] == 1), key=lambda s: s[4])
    _, offset, vaddr, _, filesz, memsz, _, _ = main_seg
    if vaddr != 0x100000:
        sys.exit(f"endereco de carga inesperado: {vaddr:#x}")
    rom = elf[offset:offset + filesz]
    (OUT / "SLUS_201.74.rom").write_bytes(rom)

    print(f"{len(files)} arquivos no disco")
    print(f"ELF sha1 {hashlib.sha1(elf).hexdigest()} ({len(elf)} bytes)")
    print(f"ROM sha1 {hashlib.sha1(rom).hexdigest()} vaddr {vaddr:#x} filesz {filesz:#x} memsz {memsz:#x}")


if __name__ == "__main__":
    main()
