#!/usr/bin/env bash
# Mede a corrida segundo a segundo. Rodar "jogo.sh montar" antes.
#   medir.sh ritmo [PISTA] [TRECHOS]   vsyncs/s de cada segundo, memoria e foto (9 trechos = ~65 s)
#   medir.sh lento [PISTA]             perfil das 2 threads mais ocupadas so nos segundos abaixo de 58,5
# PISTA: 0 = True Grits, 1 = Flip Out.
cd "$(dirname "$0")/../.." || exit 1
D=tools/teste_jogo; J=$D/jogo.sh; T=$(cygpath "$LOCALAPPDATA")/rumble-teste; L=$T/erro.log
NM=${LLVM_NM:-$LOCALAPPDATA/anvil/toolchains/llvm/bin/llvm-nm.exe}
export PS2X_PERF_LOG=1 PS2X_PERF_INTERVAL=1
modo=${1:-ritmo}; pista=${2:-0}; trechos=${3:-9}
memoria() { tasklist | awk -v r="$1" '/rumble_teste/{print r, $5, "KB"}'; }
pilotar() {
  for ((i = 0; i < $1; i++)); do
    bash $J segurar "4000 $((i % 2 ? 185 : 70)) 128 128 128"; sleep 0.8
    bash $J segurar 4000; sleep 4.5
    bash $J toque 4400 0.2; bash $J segurar 4000
    [ $((i % 4)) = 3 ] && bash $J toque 0001 1.5
  done
}
bash $J corrida "$pista"
case $modo in
  ritmo)
    inicio=$(grep -ac 'perf\]' "$L"); memoria "memoria no inicio:"
    pilotar "$trechos"
    bash $J foto "$T/medir.png" > /dev/null; echo "foto: $T/medir.png"
    memoria "memoria no fim:"; bash $J fechar
    grep -a 'perf\]' "$L" | tail -n +"$((inicio > 0 ? inicio : 1))" | grep -o 'guest_vps=[0-9.]*' | cut -d= -f2 | tr '\n' ' '; echo ;;
  lento)
    bash $J segurar 4000
    P=$(tasklist //FI "IMAGENAME eq rumble_teste.exe" //FO CSV //NH | cut -d'"' -f4)
    python $D/perfil_lento.py "$P" 42 "$(cygpath -m "$T")/rumble_teste.exe" "$(cygpath -m "$NM")" $D/perfil.py "$(cygpath -m "$L")" &
    pilotar 7; wait; bash $J fechar ;;
  *) echo "uso: medir.sh ritmo|lento [PISTA] [TRECHOS]"; bash $J fechar; exit 1 ;;
esac
