#!/usr/bin/env bash
# Baixa as ferramentas da decompilacao para dentro deste projeto. Nada e instalado no sistema.
# O conteudo baixado e codigo de terceiros: wibo executa os compiladores (.exe) nesta maquina.
#
# Uso, a partir da raiz do projeto: bash tools/setup_pilot.sh
# Windows: rode no Git Bash; precisa do uv (https://docs.astral.sh/uv/), que traz o Python certo.
#   Vem sem os compiladores: fora do wibo, que so existe para Linux e macOS, o MW 2.4 exige licenca.
set -euo pipefail
cd "$(dirname "$0")/.."

WIBO_VERSION=1.2.0
BINUTILS_VERSION=v0.10
PACKAGES=('splat64[mips]==0.50.1' rabbitizer==1.16.2 pyyaml==6.0.3)
COMPILERS="mwcps2-2.3-991202 mwcps2-2.3.3-000906 mwcps2-2.4-001213"
RELEASES=https://github.com/decompme/compilers/releases/download/compilers
BINUTILS=https://github.com/decompals/binutils-mips-ps2-decompals/releases/download/$BINUTILS_VERSION/binutils-mips-ps2-decompals
VERSIONS=pilot/tool_versions.txt

case "$(uname -s)" in
    MINGW*|MSYS*) WINDOWS=1; LOCAL_VERSIONS=pilot/tool_versions_windows.txt; DOWNLOADED=(tools/binutils) ;;
    *) WINDOWS=; LOCAL_VERSIONS=$VERSIONS; DOWNLOADED=(tools/compilers tools/binutils) ;;
esac

echo "== Ambiente Python e splat"
if [ -n "$WINDOWS" ]; then
    # O pygfxd, usado pelo splat, nao tem pacote pronto para Python 3.14 ou mais novo no Windows
    PY=.venv/Scripts/python.exe
    [ -x "$PY" ] || uv venv -q --python 3.13 .venv
    uv pip install -q --python "$PY" "${PACKAGES[@]}"
else
    PY=.venv/bin/python
    python3 -m venv .venv
    "$PY" -m pip -q install "${PACKAGES[@]}"

    echo "== wibo $WIBO_VERSION"
    curl -fsSL -o tools/wibo "https://github.com/decompals/wibo/releases/download/$WIBO_VERSION/wibo-x86_64"
    chmod +x tools/wibo

    echo "== Compiladores Metrowerks"
    for compiler in $COMPILERS; do
        mkdir -p "tools/compilers/$compiler"
        if [ "$compiler" = mwcps2-2.3-991202 ]; then
            # Esta versao so existe dentro do pacote geral, conforme values.yaml do decompme/compilers
            curl -fsSL "$RELEASES/ps2_compilers.tar.xz" \
                | tar xJ --strip-components=1 -C "tools/compilers/$compiler" "$compiler"
        else
            curl -fsSL "$RELEASES/$compiler.tar.gz" | tar xz -C "tools/compilers/$compiler"
        fi
        echo "  $compiler: $(ls "tools/compilers/$compiler" | tr '\n' ' ')"
    done
    # Tem de ser os mesmos que casaram com o jogo
    grep ' tools/compilers/' "$VERSIONS" | tr -d '\r' | sha256sum -c --quiet -
    echo "  hashes iguais aos de $VERSIONS"
fi

echo "== binutils para R5900 $BINUTILS_VERSION"
mkdir -p tools/binutils
if [ -n "$WINDOWS" ]; then
    curl -fsSL -o tools/binutils/pacote.zip "$BINUTILS-windows-x86-64.zip"
    "$PY" -m zipfile -e tools/binutils/pacote.zip tools/binutils
    rm tools/binutils/pacote.zip
else
    curl -fsSL "$BINUTILS-linux-x86-64.tar.gz" | tar xz -C tools/binutils
fi

echo "== Registro das ferramentas baixadas"
{
    [ -n "$WINDOWS" ] || sha256sum tools/wibo
    find "${DOWNLOADED[@]}" -type f -exec sha256sum {} + | sed 's/ \*/  /'
    if [ -n "$WINDOWS" ]; then uv pip freeze -q --python "$PY"; else "$PY" -m pip freeze; fi
} > "$LOCAL_VERSIONS.novo"
mv "$LOCAL_VERSIONS.novo" "$LOCAL_VERSIONS"
echo "Pronto. Versoes e hashes em $LOCAL_VERSIONS. Python do projeto: $PY"
