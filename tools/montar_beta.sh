#!/bin/bash
# Monta em build/beta uma pasta pronta para jogar: abrir "Rumble Racing.exe" com dois cliques. Uso (Git Bash):
#   tools/montar_beta.sh
# So para uso proprio: contem os dados do disco e o codigo do jogo traduzido. Nao distribuir.
# Rodar de novo atualiza o programa e mantem os saves (disc/mc0).
set -e
RAIZ=$(cd "$(dirname "$0")/.." && pwd)
B=$RAIZ/build/beta
[ -f "$RAIZ/recomp/build/rumble_recomp.exe" ] || { echo "compile o jogo antes (ver README.md)" >&2; exit 1; }
mkdir -p "$B/disc"
cp "$RAIZ/recomp/build/rumble_recomp.exe" "$B/Rumble Racing.exe"
cp -u "$RAIZ"/recomp/build/*.dll "$B/"
cp -ru "$RAIZ"/disc/{DATA,MODULES,GLBLDATA.PS2,SLUS_201.74,SYSTEM.CNF} "$B/disc/"
cat > "$B/LEIA-ME.txt" <<'T'
RUMBLE RACING - BETA

Abra "Rumble Racing.exe". F11 liga e desliga a tela cheia.
Controles de Xbox (XInput) funcionam e vibram. Sem controle, use o teclado:

  Setas ou WASD ... direcional       X ou Espaco ... X (acelerar, confirmar)
  C ou Esc ........ circulo          Z ou Num 0 .... quadrado
  V ou Num 1 ...... triangulo (voltar nos menus)
  Q / E ........... L1 / R1          Shift esq. / dir. ... L2 / R2
  Enter ........... Start            Tab ................. Select

Salvar: Game Options > Load and Save > Memory Card (PS2) > Save. O save fica em disc/mc0.
Se algo der errado, guarde rumble_log.txt e travamento* antes de abrir o jogo de novo.

Copia para uso proprio: contem os dados do seu disco. Nao distribua esta pasta.
T
sed -i 's/$/\r/' "$B/LEIA-ME.txt"
du -sh "$B"
