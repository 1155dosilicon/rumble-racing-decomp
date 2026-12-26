# Como funciona

## Do disco ao programa de Windows

```mermaid
flowchart LR
    A[Imagem do seu disco] -->|extract_disc.py| B[Arquivos do jogo]
    B -->|ps2_recomp| C[Código do jogo em C++]
    B -->|vu1_recompile.py| D[Programas do VU1 em C++]
    C --> E[Clang]
    D --> E
    F[Runtime e desvios deste projeto] --> E
    E --> G[Rumble Racing.exe]
```

1. **Extração.** `tools/extract_disc.py` lê a imagem e copia os arquivos para `disc/`.
2. **Tradução.** O `ps2_recomp`, do [PS2Recomp](https://github.com/ran-j/PS2Recomp), transforma cada função do programa do PS2
   (`SLUS_201.74`) em uma função C++. `tools/vu1_recompile.py` faz o mesmo com os programas do VU1, o processador
   que prepara os triângulos.
3. **Compilação.** O Clang compila tudo e liga ao runtime.

O instalador faz os três passos no PC de quem joga, com um Clang reduzido que vai dentro dele. Por isso o pacote não precisa
conter nada do jogo.

## O runtime

O código traduzido ainda espera encontrar um PS2. O runtime responde no lugar dele:

| Parte do PS2 | O que faz no PC |
|---|---|
| EE (processador principal) | Código traduzido para C++ |
| VU1 (geometria) | Código traduzido para C++ |
| GS (vídeo) | Imitado no processador do PC, dividido entre os núcleos |
| IOP (som, controle, disco) | Emulado: roda o driver de som original do jogo |
| SPU2 (som) | Emulado; falta o reverb |
| IPU (vídeos) | FFmpeg |
| Memory card | Pastas `mc0` e `mc1`, dentro de `disc` |

O trabalho anda em uma linha de montagem: a thread do jogo prepara o quadro, outra decodifica os pacotes gráficos, outra monta
os lotes e as demais desenham. Quando a velocidade cai, o som é esticado sem mudar o tom, para não picotar.

## Pastas do repositório

| Pasta | Conteúdo |
|---|---|
| `recomp/` | Configuração da tradução (`rumble.toml`) e desvios próprios do jogo (`rumble_overrides.cpp`) |
| `patches/` | Nossas mudanças no PS2Recomp: som, vídeo, GS, VU1 e agendador |
| `tools/` | Extração do disco, tradutor do VU1 e testes |
| `tools/instalador/` | O instalador e o programa que o empacota |
| `tools/teste_jogo/` | Dirige, fotografa e mede o jogo sozinho |
| `docs/` | Esta documentação; as notas de trabalho ficam em `docs/notas/` |
| `src/`, `include/`, `config/`, `pilot/`, `progresso/`, `docs/decomp/` | Decompilação antiga, com bytes idênticos: 700 de 1.641 funções. Está pausada e serve de referência |

Endereços, formatos e medições estão nas [notas de trabalho](notas/ESTADO.md).
