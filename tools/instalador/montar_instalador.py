#!/usr/bin/env python3
"""Monta o instalador para distribuir, sem nada do jogo. Uso (com o jogo ja compilado, ver docs/COMPILAR.md):
  python tools/instalador/montar_instalador.py VERSAO      ex.: 0.1.0-alpha
Saida: build/instalador/RumbleRacing-VERSAO-Instalador.exe. Do compilador vai so o que a compilacao do jogo abre."""
import hashlib
import os
import pathlib
import re
import shutil
import struct
import subprocess
import sys
import urllib.request
import zipfile

RAIZ = pathlib.Path(__file__).resolve().parents[2]
AQUI = pathlib.Path(__file__).resolve().parent
PS2 = RAIZ / "PS2Recomp"
BUILD = RAIZ / "recomp" / "build"
SAIDA = RAIZ / "build" / "instalador"
KIT = SAIDA / "kit"
FFMPEG = PS2 / "build/ThirdParty/ffmpeg-prefix/src/ffmpeg_external"
PYTHON = "https://www.python.org/ftp/python/3.13.11/python-3.13.11-embed-amd64.zip"


def saida(*args, **k):
    return subprocess.run([str(a) for a in args], check=True, capture_output=True, text=True, errors="replace", **k).stdout


def copiar(de, para):
    para = KIT / para
    para.parent.mkdir(parents=True, exist_ok=True)
    shutil.copy2(de, para)


def main():
    versao = sys.argv[1]
    comando = saida("ninja", "-C", BUILD, "-t", "commands", "rumble_recomp").replace("\\", "/")
    clang = pathlib.Path(re.search(r"(\S+/bin/clang\+\+\.exe) ", comando).group(1))
    llvm = clang.parents[1].resolve()
    if KIT.exists():
        shutil.rmtree(KIT)
    KIT.mkdir(parents=True)

    # Cabecalhos que alguma parte do jogo abriu.
    raizes = [(llvm, "llvm"), (PS2 / "ps2xRuntime/include", "include/runtime"), (PS2 / "ps2xRuntime/src/lib/Kernel", "include/kernel"),
              (PS2 / "ps2xIOP/include", "include/iop"), (PS2 / "build/_deps/raylib-src/src", "include/raylib")]
    raizes = [(os.path.normcase(r.resolve()) + os.sep, d) for r, d in raizes]
    for linha in sorted(set(saida("ninja", "-C", BUILD, "-t", "deps").splitlines())):
        if not linha.startswith("    "):
            continue
        f = (BUILD / linha.strip()).resolve()
        for raiz, d in raizes:
            if os.path.normcase(f).startswith(raiz):
                copiar(f, pathlib.Path(d) / str(f)[len(raiz):])

    # Bibliotecas que a ligacao abriu, e os programas com as DLLs deles.
    ligar = comando.strip().splitlines()[-1]
    ligar = re.sub(r'^.*?"cd \. && ', "", ligar).split(" && ")[0].replace("-o rumble_recomp.exe", "-Wl,-Xlink=-verbose -o teste_ligacao.exe")
    ligar = re.sub(r"-Wl,--out-implib,\S+", "", ligar)
    rsp = SAIDA / "ligar.rsp"
    rsp.write_text(ligar.split(" ", 1)[1], "utf-8")
    ligacao = subprocess.run([clang, f"@{rsp}"], cwd=BUILD, check=True, capture_output=True, text=True, errors="replace")
    for nome in re.findall(r"lld: Reading (.+)", ligacao.stdout + ligacao.stderr):
        f = pathlib.Path(nome.strip())
        if f.is_absolute() and f.exists() and os.path.normcase(f.resolve()).startswith(raizes[0][0]):
            copiar(f, pathlib.Path("llvm") / f.resolve().relative_to(llvm))
    (BUILD / "teste_ligacao.exe").unlink(missing_ok=True)
    readobj, visto = llvm / "bin/llvm-readobj.exe", set()
    fila = ["clang++.exe", "clang-23.exe", "ld.lld.exe"]
    while fila:
        nome = fila.pop()
        f = llvm / "bin" / nome
        if nome.lower() in visto or not f.exists():
            continue
        visto.add(nome.lower())
        copiar(f, f"llvm/bin/{nome}")
        fila += re.findall(r"Name: (\S+\.dll)", saida(readobj, "--coff-imports", f))
    for f in (llvm / "bin").glob("*.cfg"):
        if f.name in ("clang++.cfg", "clang.cfg", "x86_64-w64-windows-gnu.cfg", "mingw32-common.cfg"):
            copiar(f, f"llvm/bin/{f.name}")

    # O nosso lado.
    copiar(PS2 / "ps2xRuntime/src/main.cpp", "runtime/main.cpp")
    for f in ("rumble.toml", "rumble_overrides.cpp"):
        copiar(RAIZ / "recomp" / f, f"recomp/{f}")
    for f in ("extract_disc.py", "vu1_recompile.py"):
        copiar(RAIZ / "tools" / f, f"tools/{f}")
    copiar(AQUI / "montar_jogo.py", "montar_jogo.py")
    (KIT / "LEIA-ME.txt").write_bytes((AQUI / "LEIA-ME.txt").read_text("utf-8").replace("\n", "\r\n").encode())
    for f in ("ps2xRuntime/libps2_runtime.a", "ps2xIOP/libps2_iop.a", "_deps/raylib-build/raylib/libraylib.a"):
        copiar(PS2 / "build" / f, "lib/" + f.rsplit("/", 1)[1])
    for f in ("avcodec", "avutil", "swscale"):
        copiar(FFMPEG / f"bin/{f}.lib", f"lib/{f}.lib")
    fila, visto = ["avcodec-61.dll", "avutil-59.dll", "swscale-8.dll"], set()
    while fila:
        nome = fila.pop()
        f = FFMPEG / "bin" / nome
        if nome.lower() in visto or not f.exists():
            continue
        visto.add(nome.lower())
        copiar(f, f"dll/{nome}")
        fila += re.findall(r"Name: (\S+\.dll)", saida(readobj, "--coff-imports", f))
    windres = llvm / "bin/x86_64-w64-mingw32-windres.exe"
    saida(windres, "jogo.rc", KIT / "lib/jogo_manifesto.o", cwd=AQUI)
    # O tradutor guarda o caminho de um cabecalho do PC onde foi compilado: troca por letras, no mesmo tamanho.
    exe = (PS2 / "build/ps2xRecomp/ps2_recomp.exe").read_bytes()
    exe = re.sub(rb"[A-Za-z]:[/\\]+Users[/\\][^\0]*", lambda m: b"x" * len(m.group(0)), exe)
    (KIT / "ps2_recomp.exe").write_bytes(exe)

    zip_python = SAIDA / PYTHON.rsplit("/", 1)[1]
    if not zip_python.exists():
        urllib.request.urlretrieve(PYTHON, zip_python)
    with zipfile.ZipFile(zip_python) as z:
        z.extractall(KIT / "python")

    copiar(RAIZ / "LICENSE", "licencas/GPL-3.0 (este projeto e PS2Recomp).txt")
    copiar(llvm / "LICENSE.TXT", "licencas/LLVM (clang, lld, libc++).txt")
    copiar(PS2 / "build/_deps/raylib-src/LICENSE", "licencas/raylib.txt")
    copiar(KIT / "python/LICENSE.txt", "licencas/Python.txt")
    for pasta, arq in (("elfio", "LICENSE.txt"), ("fmt", "LICENSE"), ("libdwarf", "COPYING"), ("rabbitizer", "LICENSE"), ("toml11", "LICENSE")):
        copiar(PS2 / f"build/_deps/{pasta}-src/{arq}", f"licencas/{pasta}.txt")
    for f in (AQUI / "licencas").iterdir():
        copiar(f, f"licencas/{f.name}")
    (KIT / "licencas/LEIA-ME.txt").write_text(
        "Codigo-fonte deste projeto: https://github.com/1155dosilicon/rumble-racing-decomp (tag da versao)\n"
        "FFmpeg (avcodec, avutil, swscale, swresample): LGPL 2.1 ou posterior, sem alteracoes, em DLLs separadas que podem ser trocadas.\n"
        "  Codigo-fonte: https://ffmpeg.org  Compilacao: https://github.com/System233/ffmpeg-msvc-prebuilt\n"
        "elfio, fmt, libdwarf, rabbitizer e toml11 estao no tradutor (ps2_recomp.exe), usado so durante a instalacao.\n", "utf-8")

    # Nada do jogo e nada deste PC pode sair daqui.
    do_jogo = {hashlib.sha1(f.read_bytes()).digest() for p in (RAIZ / "disc", RAIZ / "recomp/output") for f in p.rglob("*")
               if f.is_file() and f.stat().st_size > 64}
    usuario = re.escape(os.environ["USERNAME"].encode())
    for f in KIT.rglob("*"):
        if f.is_file():
            dados = f.read_bytes()
            if hashlib.sha1(dados).digest() in do_jogo or dados[:4] == b"\x7fELF":
                sys.exit(f"arquivo do jogo no pacote: {f}")
            if re.search(rb"Users[/\\]+" + usuario + rb"\b", dados, re.I):
                sys.exit(f"caminho pessoal no pacote: {f}")

    pacote = SAIDA / "kit.zip"
    with zipfile.ZipFile(pacote, "w", zipfile.ZIP_DEFLATED, compresslevel=9, strict_timestamps=False) as z:
        for f in sorted(KIT.rglob("*")):
            if f.is_file():
                z.write(f, f.relative_to(KIT).as_posix())
    janela = SAIDA / "janela.exe"
    saida(windres, "instalador.rc", SAIDA / "instalador.o", cwd=AQUI)
    saida(clang, "-O2", "-std=gnu++20", "-static", "-mwindows", "-municode", "-s", "instalador.cpp", SAIDA / "instalador.o", "-lcomctl32", "-lcomdlg32",
          "-lgdi32", "-lole32", "-lshell32", "-luuid", "-o", janela, cwd=AQUI)
    final = SAIDA / f"RumbleRacing-{versao}-Instalador.exe"
    if re.search(rb"Users[/\\]+" + usuario + rb"\b", janela.read_bytes(), re.I):
        sys.exit("caminho pessoal na janela do instalador")
    dados = pacote.read_bytes()
    final.write_bytes(janela.read_bytes() + dados + struct.pack("<Q", len(dados)) + b"RRKIT001")
    pacote.unlink()
    arquivos = [f for f in KIT.rglob("*") if f.is_file()]
    print(f"{final}\n{final.stat().st_size / 2**20:.0f} MB ({len(arquivos)} arquivos, {sum(f.stat().st_size for f in arquivos) / 2**20:.0f} MB extraidos)")
    print("sha256", hashlib.sha256(final.read_bytes()).hexdigest())


if __name__ == "__main__":
    main()
