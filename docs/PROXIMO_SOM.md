# Próxima etapa: som, depois desempenho

Escrito em 21/12/2026, no branch `recomp-estatica` (nada enviado ao GitHub).
Histórico completo das correções em `PROGRESSO.md`. O caminho ativo é a recompilação
estática; `progresso/RETOMAR.txt` e o cabeçalho de `PROGRESSO.txt` ainda falam da
decompilação antiga, que está pausada.

## Onde estamos
- Corrida jogável: física, analógicos e memory card funcionando. O usuário jogou 5 minutos sem outros problemas.
- 34–49 vsyncs/s dirigindo na `True Grits` (velocidade real = 60).
- Sem som nenhum, sem vibração, vídeos `.FLM` pulados.

## Som: o que já existe
- `LIBSD.IRX` e um sexto módulo, provavelmente `AUDIO.IRX`, carregam no emulador de IOP (`PS2Recomp/ps2xIOP`).
- O SPU2 é emulado em `ps2xIOP/src/emulator/core/iop_spu2.cpp`: 48 vozes ADPCM, envelope, AutoDMA, DMA 4/7 e IRQ. Não tem reverb.
- Saída no PC: `ps2xRuntime/src/lib/ps2_audio_stream.cpp`. `PS2X_AUDIO_CAPTURE=arquivo.wav` grava a mixagem do SPU2: serve para verificar o som sem ouvir.
- Comandos IOP → jogo: `iop_rpc.cpp`, `dispatchSifCmdImport`, ordinais 12/13 → `sendSifCommand`.

## Som: o que falta
`AUDIO.IRX` importa de `sifcmd` os ordinais 4, 5, 6, 8, 10, 11, 12 e 13, e conversa por comandos SIF, não por RPC.
1. **Jogo → IOP não existe.** `sceSifSendCmd` (`Kernel/Stubs/SIF.cpp`) só copia os dados extras e ignora o comando (`a0`) e o pacote (`a1`, `a2`).
2. **O IOP não guarda os handlers.** `dispatchSifCmdImport` responde 0 sem fazer nada nos ordinais 4–11. O 10 é `sceSifAddCmdHandler`. Faltam também a tabela de comandos e os registradores (`SetSreg`/`GetSreg`); conferir o significado de cada ordinal antes de implementar.
3. **Espera do jogo:** `sub_001B6100` manda o comando `0x80000001` e espera `sceSifGetSreg(0x1F) != 0`. O guest lê isso em `rdram[0x1F7640 + reg*4]`, na função `0x0010B630`, que não foi identificada pelo analisador. O IOP precisa conseguir escrever ali.
4. **Resposta do driver:** `sub_001AB860` espera `gp+0x1AEC != 0`, escrito pelo callback `sub_001ABD80` depois que `sub_001ABA00` envia comandos por `sub_001B6290`.

Só depois disso, remover os 4 desvios em `recomp/rumble_overrides.cpp` (`0x001B6100`, `0x001AB860`, `0x001ABA00`, `0x001B6290`).
O quinto desvio (`0x001B9420`, vídeos) depende também do FFmpeg; mantê-lo.

Cuidados:
- Chunks de áudio `VAGM` seguram buffers de CD (`gp[-0x1B48]`) até o driver consumi-los. Com o som pela metade, o jogo pode travar ao carregar (ver `PROGRESSO.md`, pulo dos `.FLM`).
- O som é gerado em tempo emulado. Abaixo de 60 vsyncs/s pode ficar lento ou picotado; isso ainda não foi testado.
- A buzina (direcional para cima) é um bom teste simples; o motor testa som contínuo.

## Depois: desempenho
- O VU1 já é recompilado. `vu1Busy` ~40% inclui a entrega dos pacotes GIF, feita na thread EE.
- Próximo ganho: passar o processamento de pacotes GIF (`gs_frontend`) para a thread do GS, ociosa ~36% do tempo.
- Ainda não medido: o custo do código EE recompilado (compilado com `-O1`, em `recomp/build/CMakeCache.txt`) e outras pistas.

## Como testar
`tools/teste_jogo/jogo.sh` (Git Bash) controla o jogo sem controle físico:
`montar` (depois de compilar), `corrida`, `segurar 4000`, `foto arq.png`, `log`, `fechar`.
Usa `%LOCALAPPDATA%\rumble-teste`, com memory card próprio. **Não apagar essa pasta com `rm -rf`:** `DATA` e `MODULES` são junções para `disc/`.

Build (nesta ordem): `cmake --build PS2Recomp/build --target ps2_runtime -j 8` e depois
`cmake --build recomp/build --target rumble_recomp -j 8`.

Suíte VU1/VU/GS/memória/float/controle: 294 de 298. Ela foi montada à mão (`PS2Recomp/ps2xTest/src`, pilha de 8 MB ou mais); não há script no projeto. As 4 falhas são conhecidas (3 `sceGsExecLoadImage` e `CT32 raster writes alias`).

Depois de mexer em `PS2Recomp/` (pasta fora do git), atualizar o patch:
`git -C PS2Recomp add -N <arquivos novos>` e
`git -C PS2Recomp diff --binary --output=../patches/ps2recomp-5f8756a.patch`.

## Pendências menores
- Pontos brancos no vidro do carro.
- Carros sobrepostos na largada (`Tiberius`): não reavaliado depois da correção da física.
- `L1`/`L2` (power-ups) e `R2` (manobras) não testados.
- Vibração: `scePadSetActDirect` só responde sucesso.
