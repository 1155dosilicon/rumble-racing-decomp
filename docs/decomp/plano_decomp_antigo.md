> **STATUS: PAUSADA** — Este plano de decompilação matching foi congelado em favor do plano de recompilação estática em `docs/notas/PLANO_RECOMP.md`. O trabalho existente em `pilot/`, `src/`, `tools/build.py` e `progresso/` é mantido como referência, mas não deve ser continuado.

RUMBLE RACING (PS2, SLUS-201.74): PLANO

OBJETIVO
Executavel nativo x86_64 para Linux e Windows: o codigo do jogo compilado direto para PC, com
o hardware do PS2 substituido por uma camada fina. Sem emulador, sem online e sem mods.
O jogador usa o proprio disco; nenhum dado do jogo e distribuido.

ETAPAS
0. Base do projeto                                                               [CONCLUIDA]
1. Compilador: reproduzir os bytes originais em pelo menos 15 funcoes, com a mesma
   versao e as mesmas flags. Se falhar, seguir sem matching e validar por comportamento.
   Resultado: mwcps2-2.4-001213 -O4,p, 32 de 35 funcoes (docs/decomp/etapa1_compilador.txt).
                                                                                 [CONCLUIDA]
2. Build: reconstruir um executavel identico ao do disco.
   Resultado: python3 tools/build.py da o SHA-1 do disco, com 32 funcoes vindas de C.
   O resto ainda e assembly gerado; os dados (94 KB) vem do disco do usuario.    [CONCLUIDA]
3. Decompilacao: passar para C o jogo inteiro, sem o SDK da Sony, e descobrir os formatos de
   dados pelo codigo que os carrega.
   Jogo: 0x1201F0 a 0x1D8000, ~1.640 funcoes, 188 mil instrucoes. SDK e libs: abaixo disso.
   Progresso: python3 tools/progress.py (11,3% das instrucoes em 2026-11-05). [EM ANDAMENTO]
4. Nucleo x86_64: compilar o C em 64 bits, com memoria e ponteiros de 32 bits e a matematica do
   PS2. Pronto quando uma corrida rodar sem tela e bater com o PCSX2.
5. Hardware: trocar as chamadas do SDK por codigo nativo.
     Imagem    GS e microcodigo VU para Vulkan, reescritos como codigo nativo e shaders
     Som       SDL3, no lugar do AUDIO.IRX
     Entrada   SDL3
     Arquivos  leitura direta dos dados extraidos do disco
     Save      arquivo local, no lugar do cartao de memoria
     Filmes    decodificador nativo de FLM e IPU
6. Entrega: builds para Linux e Windows, com instalador que le o disco do usuario.
   Pronto quando o jogo puder ser jogado do comeco ao fim nos dois sistemas.

REGRAS
- Nenhum byte do jogo entra no git ou em uma release.
- Do projeto do BT3, so a ideia. Copiar codigo do port traz a licenca AGPL-3.0.
- Uma etapa so termina quando o criterio foi verificado.

PROXIMA ACAO
Ler progresso/RETOMAR.txt e docs/decomp/etapa3_decompilacao.txt.
