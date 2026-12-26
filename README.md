# Rumble Racing (PS2) no PC

Recompilação estática de *Rumble Racing* (USA, `SLUS-201.74`) para Windows x86_64. O executável do PS2 é traduzido
para C++ e ligado a um runtime que faz o papel do console. Não é um emulador de uso geral: só roda este jogo.

**Este repositório não contém o jogo.** Nenhum arquivo do disco, código gerado a partir dele ou save está aqui.
É preciso ter a sua própria cópia do disco.

| | | |
|---|---|---|
| ![Corrida](docs/imagens/corrida.jpg) | ![Menu](docs/imagens/menu.jpg) | ![Escolha do carro](docs/imagens/carros.jpg) |
| ![Manobras](docs/imagens/manobras.jpg) | ![Dois jogadores](docs/imagens/dois_jogadores.jpg) | ![Duelo](docs/imagens/duelo.jpg) |

## Como jogar (alpha 0.1)

1. Baixe o instalador em [Releases](https://github.com/1155dosilicon/rumble-racing-decomp/releases).
2. Escolha a imagem do seu disco (`.iso`, `.bin` ou `.cue`; USA, `SLUS-201.74`) e clique em **Instalar**.
3. Espere a montagem (cerca de 3 minutos em um Xeon E3-1270 v2) e clique em **Jogar**.

O instalador não traz o jogo: ele extrai o disco, traduz e compila tudo no seu PC. Precisa de Windows 10 (1903) ou
11 de 64 bits, 2,5 GB livres durante a instalação (600 MB depois) e um processador com SSE4.1. Ele não tem
assinatura digital, então o SmartScreen pode avisar: *Mais informações → Executar assim mesmo*.

Achou um problema? Abra uma [issue](https://github.com/1155dosilicon/rumble-racing-decomp/issues) com a pista, o carro e o
arquivo `rumble_log.txt` da pasta do jogo. Não envie a imagem do disco nem a pasta do jogo.

## Estado

| | |
|---|---|
| Menus, corridas, 15 pistas | funcionam |
| Som (música, motor, efeitos) | funciona, com o driver original do jogo; falta o reverb |
| Vídeos | funcionam |
| Controle | funciona, com analógicos; vibração em controles XInput (Xbox), ainda sem teste com controle físico |
| Memory card | funciona |
| Velocidade | perto de 60 vsyncs/s em um Xeon E3-1270 v2; cai com muitos efeitos na tela |
| Campeonato | avança entre as provas; copa inteira ainda não testada |
| 2 jogadores | funciona, a 42–52 vsyncs/s nos trechos pesados |

Detalhes, medições e pendências em [`docs/ESTADO.md`](docs/ESTADO.md).

## Como compilar

Precisa de Windows, Git Bash, Python 3, CMake 3.20+, Ninja e Clang (usado: 23.1.6, llvm-mingw).
Todos os comandos partem da raiz do repositório.

```bash
# 1. Arquivos do disco (imagem ISO ou BIN) para disc/
python tools/extract_disc.py "Rumble Racing (USA).bin"

# 2. PS2Recomp na versão usada, com as nossas mudanças
git clone --recursive https://github.com/ran-j/PS2Recomp.git
git -C PS2Recomp checkout --recurse-submodules 5f8756a
git -C PS2Recomp apply ../patches/ps2recomp-5f8756a.patch

# 3. Recompilador e runtime
cmake -S PS2Recomp -B PS2Recomp/build -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_EXE_LINKER_FLAGS=-static \
  -DPS2X_BUILD_TEST=OFF -DPS2X_BUILD_STUDIO=OFF -DPS2X_ENABLE_DEBUG_UI=OFF -DPS2X_ENABLE_LTO=OFF \
  -DPS2X_ENABLE_RUNTIME_LOGS=OFF -DPS2X_ENABLE_FFMPEG=ON
cmake --build PS2Recomp/build --target ps2_recomp ps2_runtime -j 8

# 4. Traduz o jogo para C++ (recomp/output/) e compila
PS2Recomp/build/ps2xRecomp/ps2_recomp.exe recomp/rumble.toml
cmake -S recomp -B recomp/build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_COMPILER=clang++ \
  -DCMAKE_CXX_FLAGS_RELEASE="-O2 -DNDEBUG"
cmake --build recomp/build --target rumble_recomp -j 8

# 5. Joga (F11: tela cheia)
recomp/build/rumble_recomp.exe disc/SLUS_201.74

# Opcional: pasta pronta em build/beta, que abre com dois cliques (uso próprio, não distribuir)
bash tools/montar_beta.sh

# Opcional: instalador para distribuir (sem nada do jogo), em build/instalador
python tools/instalador/montar_instalador.py 0.1.0-alpha
```

## Pastas

| Pasta | Conteúdo |
|---|---|
| `recomp/` | configuração da recompilação e desvios próprios do jogo |
| `patches/` | nossas mudanças no PS2Recomp (som, vídeo, GS, VU1, agendador) |
| `tools/` | extração do disco, recompilador do VU1, testes; `tools/teste_jogo/` dirige e mede o jogo sozinho; `tools/instalador/` faz o instalador |
| `docs/` | [estado atual](docs/ESTADO.md), [histórico das correções](docs/HISTORICO.md), [plano](docs/PLANO_RECOMP.md) |
| `src/`, `include/`, `config/`, `pilot/`, `progresso/`, `docs/decomp/` | decompilação antiga, com bytes idênticos: 700 de 1.641 funções; pausada, usada como referência |

## Créditos e licença

Baseado no [PS2Recomp](https://github.com/ran-j/PS2Recomp), de ran-j e colaboradores, sob GPL-3.0; o código deste
projeto segue a mesma licença ([`LICENSE`](LICENSE)). *Rumble Racing* pertence à Electronic Arts, que não tem relação
com este projeto.
