#!/bin/bash
# Testa o jogo sem controle fisico e sem tocar no save do usuario. Uso (Git Bash):
#   jogo.sh montar              liga o executavel de teste (depois de compilar recomp/build)
#   jogo.sh corrida [N]         abre o jogo e larga na N-esima pista a direita: 0 True Grits, 1 Flip Out (~45 s)
#                               com CLASSE=2 CARRO=5, larga com o Tiberius Elite (exige liberar_pistas.py --carros)
#   jogo.sh abrir               so abre o jogo
#                               com RUMBLE_FILME=PAYOFF.FLM ou CREDITS.FLM, esse video toca no lugar da INTRO
#   jogo.sh menu                abre e vai ate o menu principal, pulando a INTRO (~30 s)
#   jogo.sh toque MASCARA [S]   aperta por S segundos (padrao 0.13) e solta
#   jogo.sh segurar "MASCARA [LX LY RX RY]"
#   jogo.sh foto ARQ.png        captura a janela
#   jogo.sh log [N]             ultimas linhas de metricas
#   jogo.sh fechar
# Mascaras: X 4000, O 2000, quadrado 8000, triangulo 1000, L1 0400, R1 0800, L2 0100, R2 0200,
#           start 0008, select 0001, cima 0010, baixo 0040, esquerda 0080, direita 0020
set -e
AQUI=$(cd "$(dirname "$0")" && pwd)
RAIZ=$(cd "$AQUI/../.." && pwd)
# Pasta separada: tem memory card proprio. DATA e MODULES sao juncoes para disc/:
# nunca apague esta pasta com rm -rf; remova antes as juncoes com rmdir.
JOGO=${RUMBLE_TESTE:-$RAIZ/build/rumble-teste}
BUILD=${RUMBLE_BUILD:-$RAIZ/recomp/build}
PAD=$JOGO/pad.txt
EXE=$JOGO/rumble_teste.exe

montar() {
    mkdir -p "$JOGO/disc"
    for d in DATA MODULES; do
        [ -e "$JOGO/disc/$d" ] || powershell -NoProfile -Command "New-Item -ItemType Junction -Path '$(cygpath -w "$JOGO/disc/$d")' -Target '$(cygpath -w "$RAIZ/disc/$d")' | Out-Null"
    done
    for f in SLUS_201.74 SYSTEM.CNF GLBLDATA.PS2; do [ -e "$JOGO/disc/$f" ] || cp "$RAIZ/disc/$f" "$JOGO/disc/"; done
    local cmd cxx obj=$(cygpath -m "$JOGO/pad_teste.o")
    cmd=$(ninja -C "$BUILD" -t commands rumble_recomp | tail -1 | sed 's/^.*cd \. && //; s/ && .*$//' | tr '\\' '/')
    cxx=${cmd%% *}
    "$cxx" -O2 -std=gnu++20 -msse4.1 -I"$(cygpath -m "$RAIZ/PS2Recomp/ps2xRuntime/include")" -I"$(cygpath -m "$RAIZ/PS2Recomp/ps2xIOP/include")" -c "$(cygpath -m "$AQUI/pad_teste.cpp")" -o "$obj"
    echo "${cmd#* }" | sed "s# -o rumble_recomp.exe# $obj -o $(cygpath -m "$EXE")#; s# -Wl,--out-implib,[^ ]*##" > "$JOGO/link.rsp"
    (cd "$BUILD" && "$cxx" "@$(cygpath -m "$JOGO/link.rsp")")
    "$cxx" -O2 -std=gnu++20 -msse4.1 -I"$(cygpath -m "$RAIZ/PS2Recomp/ps2xRuntime/include")" "$(cygpath -m "$AQUI/gs_replay.cpp")" \
        "$(cygpath -m "$RAIZ/PS2Recomp/build/ps2xRuntime/libps2_runtime.a")" -o "$(cygpath -m "$JOGO/gs_replay.exe")"
    local glfw="$RAIZ/PS2Recomp/build/_deps"
    "$cxx" -O2 -std=gnu++20 -msse4.1 -static -I"$(cygpath -m "$RAIZ/PS2Recomp/ps2xRuntime/include")" \
        -I"$(cygpath -m "$glfw/raylib-src/src/external/glfw/include")" "$(cygpath -m "$AQUI/gs_gpu_replay.cpp")" \
        "$(cygpath -m "$RAIZ/PS2Recomp/build/ps2xRuntime/libps2_runtime.a")" "$(cygpath -m "$glfw/raylib-build/raylib/libraylib.a")" \
        -lopengl32 -lgdi32 -lwinmm -o "$(cygpath -m "$JOGO/gs_gpu_replay.exe")"
    cp -u "$BUILD"/*.dll "$JOGO/" 2> /dev/null || true # FFmpeg
    ls -la "$EXE"
}
segurar() { echo "$1" > "$PAD"; }
toque() { segurar "$1"; sleep "${2:-0.13}"; segurar 0; }
abrir() {
    segurar 0
    cd "$JOGO"
    RUMBLE_PAD=$(cygpath -m "$PAD") PS2X_GS_STATS=1 nohup "$EXE" disc/SLUS_201.74 > "$JOGO/saida.log" 2> "$JOGO/erro.log" &
}
filmes() { grep -ac "\[MPEG\] movie $1" "$JOGO/erro.log" || true; }
esperar_filme() { # started|ended N: espera ate o N-esimo, no maximo 40 s
    for ((i = 0; i < 160; i++)); do [ "$(filmes "$1")" -ge "$2" ] && return; sleep 0.25; done
    echo "o video $2 nao chegou a '$1'" >&2; return 1
}
menu() { # passa pelo memory card e pula a INTRO (a EAGAMES o jogo nao deixa pular)
    abrir; sleep 9; toque 4000 0.3
    esperar_filme started 2; sleep 1; toque 4000 0.3
    esperar_filme ended 2; sleep 5
}
escolher_carro() { # na tela de carros: CLASSE desce ate a categoria, CARRO anda para a direita
    local i
    for ((i = 0; i < ${CLASSE:-0}; i++)); do toque 0040; sleep 0.8; done
    for ((i = 0; i < ${CARRO:-0}; i++)); do toque 0020; sleep 1.2; done
}
corrida() {
    menu
    for t in 3 3; do toque 4000 0.5; sleep $t; done
    escolher_carro; toque 4000 0.5; sleep 3
    for ((i = 0; i < ${1:-0}; i++)); do toque 0020; sleep 1; done
    for t in 4 1; do toque 4000 0.5; sleep $t; done
}

case "$1" in
montar) montar ;;
abrir) abrir ;;
menu) menu ;;
corrida) corrida "$2" ;;
carro) escolher_carro ;;
toque) toque "$2" "$3" ;;
segurar) segurar "$2" ;;
foto) powershell -NoProfile -ExecutionPolicy Bypass -File "$(cygpath -m "$AQUI/foto.ps1")" "$(cygpath -w "$2")" ;;
log) grep -a 'stats\]' "$JOGO/erro.log" | tail -"${2:-6}" ;;
fechar) taskkill //F //IM rumble_teste.exe > /dev/null ;;
*) sed -n '2,16p' "$0" ;;
esac
