# Próxima etapa: desempenho (som concluído)

Atualizado em 22/12/2026, no branch `recomp-estatica` (nada enviado ao GitHub).
Histórico completo das correções em `PROGRESSO.md`. O caminho ativo é a recompilação
estática; `progresso/RETOMAR.txt` e o cabeçalho de `PROGRESSO.txt` ainda falam da
decompilação antiga, que está pausada.

## Onde estamos
- Corrida jogável, com som: música, menus, motor e buzina. O `AUDIO.IRX` real roda no emulador de IOP.
- Conferido por gravação e espectrograma; falta o usuário ouvir e aprovar.
- 40–59 vsyncs/s dirigindo na `True Grits` (velocidade real = 60).
- Sem reverb, sem vibração, vídeos `.FLM` pulados.

## Som: como funciona
- Jogo e driver trocam SREGs (`0x1E`/`0x1F`: endereço e tamanho do buffer) e depois comandos SIF `0` de 64 bytes, com confirmação (`+0x1C`: 2 = dados, 3 = confirmação; `+0x1D`: tipo; `+0x1E`: posição na fila).
- Jogo → IOP: `sceSifSendCmd` (`Kernel/Stubs/SIF.cpp`) → `IopSubsystem::sendSifCommand` → fila no `iop_emulator.cpp` → `IopRpcBridge::deliverCommand`.
- IOP → jogo: `dispatchSifCmdImport` 12/13 → `dispatchSifCommand`. O comando `0x80000001` grava o SREG direto.
- Os handlers de vblank do IOP (`vblank:8/9`) são chamados: o driver tira deles o seu relógio.
- `recomp/rumble_overrides.cpp` liga `0x10B630`, `0x10B648` e `0x10BB50` às versões do runtime. Resta um só desvio: `0x001B9420` (vídeos).
- Heap do jogo: o limite passou de `0x1F00000` para `0x1FC0000`. Antes o jogo encolhia o pool principal até ocupar tudo e o buffer de som não cabia; era o antigo "esgotamento do `guestMalloc`". Os pools internos do runtime foram para `0x80000`–`0xB1000`, área do kernel do PS2.
- Abaixo de 60 vsyncs/s, `Spu2TimeStretcher` (`ps2_audio_stream.cpp`) alonga o som sem mudar o tom, até metade da velocidade.

Diagnóstico (variáveis de ambiente):
- `PS2X_SIF_TRACE=40`: imprime os primeiros 40 comandos SIF.
- `PS2X_AUDIO_CAPTURE=arq.wav`: mixagem do SPU2. `PS2X_AUDIO_HOST_CAPTURE=arq.raw`: o que vai para a placa (s16le, estéreo, 48 kHz).
- `PS2X_PERF_LOG=1`: vsyncs/s e cortes de áudio (`audio_underruns`) a cada 5 s.

## Som: o que falta
- Reverb: o driver chama `sceSdSetEffectAttr` (`libsd:23`), mas `iop_spu2.cpp` não emula o efeito. Não foi verificado quais pistas o usam.
- Vídeos `.FLM`: dependem do FFmpeg. Os chunks `VAGM` ainda não foram testados com o driver ativo.

## Desempenho
- O VU1 já é recompilado. `vu1Busy` ~35–40% inclui a entrega dos pacotes GIF, feita na thread EE.
- Próximo ganho: passar o processamento de pacotes GIF (`gs_frontend`) para a thread do GS, que fica ociosa boa parte do tempo.
- Ainda não medido: o custo do emulador de IOP com o driver de som ativo, o do código EE recompilado (compilado com `-O1`, em `recomp/build/CMakeCache.txt`) e outras pistas.

## Como testar
`tools/teste_jogo/jogo.sh` (Git Bash) controla o jogo sem controle físico:
`montar` (depois de compilar), `corrida`, `segurar 4000`, `foto arq.png`, `log`, `fechar`.
Usa `%LOCALAPPDATA%\rumble-teste`, com memory card próprio. **Não apagar essa pasta com `rm -rf`:** `DATA` e `MODULES` são junções para `disc/`.

Build (nesta ordem): `cmake --build PS2Recomp/build --target ps2_runtime -j 8` e depois
`cmake --build recomp/build --target rumble_recomp -j 8`.

`tools/testes_runtime.sh` compila e roda todas as suítes (~1 min). Esperado: as 5 do IOP com saída 0 e `ps2x_tests` com 545 de 550.
As 5 falhas são conhecidas: 3 `sceGsExecLoadImage`, `CT32 raster writes alias` e `IPU init executes its guest helper` (exige um endereço de outro jogo, removido de propósito).

Depois de mexer em `PS2Recomp/` (pasta fora do git), atualizar o patch:
`git -C PS2Recomp add -N <arquivos novos>` e
`git -C PS2Recomp diff --binary --output=../patches/ps2recomp-5f8756a.patch`.

## Pendências menores
- Pontos brancos no vidro do carro.
- Carros sobrepostos na largada (`Tiberius`): não reavaliado depois da correção da física.
- `L1`/`L2` (power-ups) e `R2` (manobras) não testados.
- Vibração: `scePadSetActDirect` só responde sucesso.
