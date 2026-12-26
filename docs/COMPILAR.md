# Compilar do zero

Para só jogar, use o [instalador](../README.md#como-instalar). Esta página é para quem quer mexer no código.

## O que você precisa

- Windows de 64 bits e Git Bash
- Python 3, CMake 3.20 ou mais novo e Ninja
- Clang (usado aqui: 23.1.6, do llvm-mingw)
- A [imagem do seu disco](DISCO.md)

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

## Depois de mudar algo

| Mudou | Compile de novo |
|---|---|
| `PS2Recomp/ps2xRuntime` ou `ps2xIOP` | `cmake --build PS2Recomp/build --target ps2_runtime -j 8` e depois o jogo |
| `recomp/rumble_overrides.cpp` | `cmake --build recomp/build --target rumble_recomp -j 8` |
| `recomp/rumble.toml` | O passo 4 inteiro |

A pasta `PS2Recomp/` fica fora do git. Para guardar uma mudança nela, atualize o patch:

```bash
git -C PS2Recomp add -N .
git -C PS2Recomp diff --binary --output=../patches/ps2recomp-5f8756a.patch
```

## Testes

```bash
bash tools/testes_runtime.sh        # testes do runtime; as falhas conhecidas estão em docs/notas/ESTADO.md
bash tools/teste_jogo/jogo.sh       # a lista de comandos está no começo do arquivo
```

`tools/teste_jogo` usa `build/rumble-teste`, com um memory card separado. **Não apague essa pasta com `rm -rf`:** ela tem
junções que apontam para `disc/`.

## Problemas comuns

- **O jogo não abre depois de compilado:** faltam as DLLs do FFmpeg ao lado do executável. O CMake as copia para `recomp/build`.
- **O patch não se aplica:** confira se o PS2Recomp está no commit `5f8756a`, sem outras mudanças.
