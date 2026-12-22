#!/usr/bin/env bash
# Mede a corrida segundo a segundo. Rodar "jogo.sh montar" antes.
#   medir.sh ritmo [PISTA] [SEGUNDOS] [opcoes do piloto.py]   piloto segue a linha da IA; vsyncs/s, memoria e foto
#       opcoes uteis: --nitro, --poderes, --manobras, --ritmo S. Se o jogo travar, mostra travamento.txt e o deixa aberto.
#   medir.sh lento [PISTA]             perfil das 2 threads mais ocupadas so nos segundos abaixo de 58,5
#   medir.sh pistas [N...]             corrida curta em cada pista (padrao: todas), ~50 s cada; fotos em build/rumble-teste/pistas
#       precisa de um save com as pistas abertas e o cursor na True Grits (liberar_pistas.py SAVE SAIDA --cursor)
# PISTA: 0 = True Grits, 1 = Flip Out; com tudo aberto, a ordem de NOMES abaixo.
cd "$(dirname "$0")/../.." || exit 1
D=tools/teste_jogo; J=$D/jogo.sh; T=$PWD/build/rumble-teste; L=$T/erro.log
NM=${LLVM_NM:-$LOCALAPPDATA/anvil/toolchains/llvm/bin/llvm-nm.exe}
export PS2X_PERF_LOG=1 PS2X_PERF_INTERVAL=1
modo=${1:-ritmo}; pista=${2:-0}; segundos=${3:-60}
memoria() { tasklist | awk -v r="$1" '/rumble_teste/{print r, $5, "KB"}'; }
pilotar() {
  for ((i = 0; i < $1; i++)); do
    bash $J segurar "4000 $((i % 2 ? 185 : 70)) 128 128 128"; sleep 0.8
    bash $J segurar 4000; sleep 4.5
    bash $J toque 4400 0.2; bash $J segurar 4000
    [ $((i % 4)) = 3 ] && bash $J toque 0001 1.5
  done
}
NOMES=("True Grits" "Flip Out" "Car Go" "So Refined" "Passing Through" "Sun Burn" "Falls Down" "The Gauntlet"
       "Touch and Go" "Surf and Turf" "Coal Cuts" "Wild Kingdom" "Over Easy" "Outer Limits" "Circus Minimus")
pistas() {
  local F=$T/pistas cursor=-1 n p t i saida
  mkdir -p "$F"; [ $# = 0 ] && set -- "${!NOMES[@]}"
  for n; do
    [ $cursor = -1 ] && { rm -f "$T/travamento.txt"; bash $J menu || return 1; cursor=0; }
    p=$F/$(printf %02d "$n"); rm -f "$p"_*
    echo "== $n ${NOMES[n]}"
    for t in 3 3 3; do bash $J toque 4000 0.5; sleep $t; done
    for ((i = (n - cursor + 15) % 15; i > 0; i--)); do bash $J toque 0020; sleep 0.8; done
    cursor=$n; bash $J foto "${p}_menu.png" > /dev/null
    for t in 4 1; do bash $J toque 4000 0.5; sleep $t; done
    for t in 1 2; do
      python $D/piloto.py 16; saida=$?
      bash $J foto "${p}_$t.png" > /dev/null
      [ $saida = 0 ] || break
    done
    if [ $saida != 0 ]; then
      echo "PROBLEMA: piloto saiu com $saida"; cp "$T/erro.log" "${p}_erro.log"
      [ -f "$T/travamento.txt" ] && cp "$T/travamento.txt" "${p}_travamento.txt"
      bash $J fechar; cursor=-1; sleep 1; continue
    fi
    bash $J toque 0008 0.3; sleep 1; bash $J toque 0010 0.2; sleep 0.5; bash $J toque 4000 0.3; sleep 0.5
    bash $J toque 0020 0.2; sleep 0.5; bash $J toque 4000 0.3; sleep 4
    memoria memoria
  done
  grep -a "LOST" "$L"; bash $J fechar
}
[ "$modo" = pistas ] && { pistas "${@:2}"; exit; }
bash $J corrida "$pista"
case $modo in
  ritmo)
    rm -f "$T/travamento.txt"; memoria "memoria no inicio:"
    python $D/piloto.py "$segundos" "${@:4}"; saida=$?
    [ $saida = 3 ] && { cat "$T/travamento.txt"; exit 3; }
    bash $J foto "$T/medir.png" > /dev/null; echo "foto: $T/medir.png"
    memoria "memoria no fim:"; bash $J fechar; exit $saida ;;
  lento)
    bash $J segurar 4000
    P=$(tasklist //FI "IMAGENAME eq rumble_teste.exe" //FO CSV //NH | cut -d'"' -f4)
    python $D/perfil_lento.py "$P" 42 "$(cygpath -m "$T")/rumble_teste.exe" "$(cygpath -m "$NM")" $D/perfil.py "$(cygpath -m "$L")" &
    pilotar 7; wait; bash $J fechar ;;
  *) echo "uso: medir.sh ritmo|lento|pistas [PISTA] [SEGUNDOS] [opcoes]"; bash $J fechar; exit 1 ;;
esac
