#!/usr/bin/env bash
# Baixa as ferramentas do piloto para dentro deste projeto. Nada e instalado no sistema.
# O conteudo baixado e codigo de terceiros: wibo executa os compiladores (.exe) nesta maquina.
#
# Uso, a partir da raiz do projeto: bash tools/setup_pilot.sh
set -euo pipefail
cd "$(dirname "$0")/.."

WIBO_VERSION=1.2.0
BINUTILS_VERSION=v0.10
COMPILERS="mwcps2-2.3-991202 mwcps2-2.3.3-000906 mwcps2-2.4-001213"
RELEASES=https://github.com/decompme/compilers/releases/download/compilers

echo "== Ambiente Python e splat"
python3 -m venv .venv
.venv/bin/pip -q install 'splat64[mips]' rabbitizer pyyaml

echo "== wibo $WIBO_VERSION"
curl -fsSL -o tools/wibo "https://github.com/decompals/wibo/releases/download/$WIBO_VERSION/wibo-x86_64"
chmod +x tools/wibo

echo "== Compiladores Metrowerks"
mkdir -p tools/compilers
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

echo "== binutils para R5900 $BINUTILS_VERSION"
mkdir -p tools/binutils
curl -fsSL "https://github.com/decompals/binutils-mips-ps2-decompals/releases/download/$BINUTILS_VERSION/binutils-mips-ps2-decompals-linux-x86-64.tar.gz" \
    | tar xz -C tools/binutils

echo "== Registro das ferramentas baixadas"
{
    sha256sum tools/wibo
    find tools/compilers tools/binutils -type f -exec sha256sum {} +
    .venv/bin/pip freeze
} > pilot/tool_versions.txt
echo "Pronto. Versoes e hashes em pilot/tool_versions.txt"
