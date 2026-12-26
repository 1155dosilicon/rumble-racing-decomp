"""Monta o jogo no PC de quem instala, a partir da imagem do disco dele. Chamado por instalador.exe:
  python montar_jogo.py IMAGEM DESTINO
Roda na pasta do pacote extraido. Linhas "@N texto" na saida informam o progresso (0 a 100) para a janela."""
import concurrent.futures as cf
import ctypes
import hashlib
import os
import pathlib
import re
import shutil
import subprocess
import sys

ELF_SHA1 = "877be26612f103fb7b9a42ec9329753c3f23921b"
SEM_JANELA = 0x08000000
KIT = pathlib.Path(__file__).resolve().parent
sys.stdout.reconfigure(encoding="utf-8", errors="replace", line_buffering=True)


def progresso(n, texto):
    print(f"@{n} {texto}")


def rodar(args, erro):
    args = [str(KIT / args[0]), *args[1:]]
    r = subprocess.run(args, cwd=KIT, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, creationflags=SEM_JANELA)
    saida = r.stdout.decode("utf-8", "replace")
    if r.returncode:
        print(" ".join(map(str, args))[:2000])
        print(saida[-6000:])
        sys.exit(erro)
    return saida


def imagem(caminho):
    p = pathlib.Path(caminho)
    if p.suffix.lower() == ".cue":
        nome = re.search(r'FILE\s+"([^"]+)"', p.read_text("utf-8", "replace"))
        if not nome:
            sys.exit("O arquivo .cue não aponta para nenhum .bin. Escolha o .bin.")
        p = p.parent / nome.group(1)
    if p.suffix.lower() in (".chd", ".cso", ".zso", ".gz", ".zip", ".7z", ".rar"):
        sys.exit("A imagem está compactada. Converta ou extraia para .iso ou .bin e tente de novo.")
    if not p.is_file():
        sys.exit(f"Arquivo não encontrado: {p}")
    return p


def tarefas_em_paralelo():
    class M(ctypes.Structure):
        _fields_ = [("n", ctypes.c_ulong), ("uso", ctypes.c_ulong)] + [(c, ctypes.c_ulonglong) for c in "abcdefg"]
    m = M()
    m.n = ctypes.sizeof(m)
    ctypes.windll.kernel32.GlobalMemoryStatusEx(ctypes.byref(m))
    livre = m.b / 2**30  # memoria fisica disponivel; cada compilacao usa perto de 1 GB no pior caso
    return max(1, min(os.cpu_count() or 2, int(livre)))


def main():
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    img, destino = imagem(sys.argv[1]), pathlib.Path(sys.argv[2])

    progresso(5, "Lendo o disco...")
    rodar([sys.executable, "tools/extract_disc.py", str(img)],
          "Não consegui ler a imagem. Ela precisa ser um .iso ou .bin inteiro de Rumble Racing (USA).")
    elf = KIT / "disc" / "SLUS_201.74"
    if hashlib.sha1(elf.read_bytes()).hexdigest() != ELF_SHA1:
        sys.exit("Este disco não é a versão suportada. É preciso Rumble Racing (USA), SLUS-201.74, sem modificações.")

    progresso(12, "Traduzindo o jogo...")
    saida = KIT / "recomp" / "output"
    saida.mkdir(parents=True, exist_ok=True)
    rodar(["ps2_recomp.exe", "recomp/rumble.toml"], "A tradução do jogo falhou.")
    obj = KIT / "obj"
    obj.mkdir(exist_ok=True)
    rodar([sys.executable, "tools/vu1_recompile.py", "disc/SLUS_201.74", "obj/vu1_programs.cpp"], "A tradução do VU1 falhou.")

    # Como recomp/CMakeLists.txt: grupos de 32 arquivos, e os gigantes sozinhos e sem otimizacao.
    sozinhos = {"register_functions.cpp", "sub_001D7BB0_0x1d7bb0.cpp", "sub_001E5AB0_0x1e5ab0.cpp", "sub_001E6940_0x1e6940.cpp",
                "sub_001E7078_0x1e7078.cpp", "sub_001E85A0_0x1e85a0.cpp"}
    fontes = [("recomp/rumble_overrides.cpp", "-O2"), ("obj/vu1_programs.cpp", "-O3"), ("runtime/main.cpp", "-O2")]
    comuns = []
    for f in sorted(saida.glob("*.cpp"), key=lambda f: f.name):
        if f.name in sozinhos:
            fontes.append((f"recomp/output/{f.name}", "-O0"))
        else:
            comuns.append(f.name)
    if len(comuns) < 1000:
        sys.exit(f"A tradução do jogo ficou incompleta ({len(comuns)} arquivos).")
    for i in range(0, len(comuns), 32):
        u = obj / f"grupo_{i // 32}.cpp"
        u.write_text("".join(f'#include "{n}"\n' for n in comuns[i:i + 32]), "utf-8")
        fontes.append((f"obj/{u.name}", "-O2"))

    clang = "llvm/bin/clang++.exe"
    base = [clang, '-DPS2X_DEFAULT_BOOT_ELF="disc/SLUS_201.74"', "-DPS2X_HAS_FFMPEG=1", "-DPS2_RUNTIME_LOGS=0", "-DNDEBUG",
            "-Irecomp/output", "-Iinclude/runtime", "-Iinclude/kernel", "-Iinclude/iop", "-Iinclude/raylib",
            "-std=gnu++20", "-msse4.1", "-w"]
    objetos = [f"obj/{pathlib.Path(f).stem}.o" for f, _ in fontes]
    # Os maiores primeiro, para nenhum sobrar sozinho no fim.
    ordem = sorted(range(len(fontes)), key=lambda i: (not fontes[i][0].endswith(("vu1_programs.cpp", "main.cpp")), i))
    n = tarefas_em_paralelo()
    print(f"{len(fontes)} partes, {n} por vez")
    feito = 0
    progresso(18, "Compilando o jogo (alguns minutos)...")
    with cf.ThreadPoolExecutor(n) as fila:
        pendentes = [fila.submit(rodar, base + [fontes[i][1], "-c", fontes[i][0], "-o", objetos[i]], "A compilação falhou.") for i in ordem]
        try:
            for p in cf.as_completed(pendentes):
                p.result()
                feito += 1
                progresso(18 + 72 * feito // len(fontes), f"Compilando o jogo... {feito} de {len(fontes)}")
        except SystemExit:
            fila.shutdown(cancel_futures=True)
            raise

    progresso(91, "Finalizando...")
    (obj / "ligar.rsp").write_text(" ".join(objetos), "utf-8")
    rodar([clang, "-static", "-mwindows", "@obj/ligar.rsp", "lib/jogo_manifesto.o", "lib/libps2_runtime.a", "lib/libps2_iop.a", "lib/libraylib.a",
           "lib/avcodec.lib", "lib/avutil.lib", "lib/swscale.lib", "-lwinmm", "-lgdi32", "-lopengl32", "-lws2_32", "-lole32",
           "-lshell32", "-luser32", "-ladvapi32", "-o", "obj/jogo.exe"], "A ligação do programa falhou.")

    progresso(95, "Copiando os arquivos...")
    destino.mkdir(parents=True, exist_ok=True)
    shutil.copy2(obj / "jogo.exe", destino / "Rumble Racing.exe")
    for f in [*(KIT / "dll").iterdir(), KIT / "LEIA-ME.txt"]:
        shutil.copy2(f, destino / f.name)
    shutil.copytree(KIT / "licencas", destino / "licencas", dirs_exist_ok=True)
    (destino / "disc").mkdir(exist_ok=True)  # os saves ficam em disc/mc0 e nao sao tocados
    for nome in ("DATA", "MODULES"):
        shutil.copytree(KIT / "disc" / nome, destino / "disc" / nome, dirs_exist_ok=True)
    for nome in ("GLBLDATA.PS2", "SLUS_201.74", "SYSTEM.CNF"):
        shutil.copy2(KIT / "disc" / nome, destino / "disc" / nome)
    progresso(100, "Pronto!")


if __name__ == "__main__":
    main()
