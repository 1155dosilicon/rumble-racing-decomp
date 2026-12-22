# Próxima etapa: desempenho (som concluído)

Atualizado em 22/12/2026, no branch `recomp-estatica` (nada enviado ao GitHub).
Histórico completo das correções em `PROGRESSO.md`. O caminho ativo é a recompilação
estática; `progresso/RETOMAR.txt` e o cabeçalho de `PROGRESSO.txt` ainda falam da
decompilação antiga, que está pausada.

## Onde estamos
- Corrida jogável, com som: música, menus, motor e buzina. O `AUDIO.IRX` real roda no emulador de IOP.
- O usuário jogou 8 min na `True Grits` e na `Flip Out` depois da Correção #20 e ainda notou desacelerações no som em partes das pistas. A Correção #21 atacou isso; falta ele testar de novo.
- Medido a cada segundo, em ~65 s de cada pista (60 = velocidade real): pior segundo 57,7 na `True Grits` (antes 52) e 56,7 na largada da `Flip Out`; o resto em 59–60.
- Sem reverb, sem vibração, vídeos `.FLM` pulados.

## Ao retomar
1. Perguntar ao usuário como ficou o som na `True Grits` (estrada com silos) e na `Flip Out` (galpão com ventiladores) depois da Correção #21. Os prints dele ficam em `uma pasta local`.
2. Se ainda houver quedas: `medir.sh ritmo` e `medir.sh lento` (abaixo) na pista citada e atacar as funções quentes (ver "Desempenho").
3. Se estiver bom, escolher com ele: reverb, vídeos `.FLM` ou as pendências menores.

## Som: como funciona
- Jogo e driver trocam SREGs (`0x1E`/`0x1F`: endereço e tamanho do buffer) e depois comandos SIF `0` de 64 bytes, com confirmação (`+0x1C`: 2 = dados, 3 = confirmação; `+0x1D`: tipo; `+0x1E`: posição na fila).
- Jogo → IOP: `sceSifSendCmd` (`Kernel/Stubs/SIF.cpp`) → `IopSubsystem::sendSifCommand` → fila no `iop_emulator.cpp` → `IopRpcBridge::deliverCommand`.
- IOP → jogo: `dispatchSifCmdImport` 12/13 → `dispatchSifCommand`. O comando `0x80000001` grava o SREG direto.
- Os handlers de vblank do IOP (`vblank:8/9`) são chamados: o driver tira deles o seu relógio.
- `recomp/rumble_overrides.cpp` liga `0x10B630`, `0x10B648` e `0x10BB50` às versões do runtime. Resta um só desvio: `0x001B9420` (vídeos).
- Heap do jogo: o limite passou de `0x1F00000` para `0x1FC0000`. Antes o jogo encolhia o pool principal até ocupar tudo e o buffer de som não cabia; era o antigo "esgotamento do `guestMalloc`". Os pools internos do runtime foram para `0x80000`–`0xB1000`, área do kernel do PS2.
- Abaixo de 60 vsyncs/s, `Spu2TimeStretcher` (`ps2_audio_stream.cpp`) alonga o som sem mudar o tom, até metade da velocidade. Quedas de ~1 s são absorvidas pela reserva (125 ms) antes de alongar.

Diagnóstico (variáveis de ambiente):
- `PS2X_SIF_TRACE=40`: imprime os primeiros 40 comandos SIF.
- `PS2X_AUDIO_CAPTURE=arq.wav`: mixagem do SPU2. `PS2X_AUDIO_HOST_CAPTURE=arq.raw`: o que vai para a placa (s16le, estéreo, 48 kHz).
- `PS2X_PERF_LOG=1`: vsyncs/s e cortes de áudio (`audio_underruns`) a cada 5 s.

## Som: o que falta
- Reverb: o driver chama `sceSdSetEffectAttr` (`libsd:23`), mas `iop_spu2.cpp` não emula o efeito. Não foi verificado quais pistas o usam.
- Vídeos `.FLM`: dependem do FFmpeg. Os chunks `VAGM` ainda não foram testados com o driver ativo.

## Desempenho
- Threads: EE (jogo, VU1, IOP) → `GIFThread` (decodifica pacotes, `GS::setAsyncPackets`) → `GSThread` (prepara os lotes) → desenhistas.
- Pacotes que mexem em `SIGNAL`/`FINISH`/`LABEL`/`DISPFB` e qualquer outra chamada ao `GS` esperam a fila de pacotes esvaziar. A captura do quadro no vblank vai como marcador na fila. `PS2X_GIF_ASYNC=0` desliga a thread.
- Nos trechos pesados, EE e GS ficam perto de 90%. Próximos alvos: `QueuePrimitive`/`SubmitUnlocked` no GS; VU1 e IOP no EE.
- Ainda não medido: outras pistas, 2 jogadores e uma corrida completa com muitos power-ups.
- `PS2X_PERF_INTERVAL=1` mede a cada segundo: médias de 5 s escondem as quedas que se ouvem.
- `tools/teste_jogo/perfil.py` amostra as threads e lista as funções quentes. Atenção: funções internas das DLLs aparecem com o nome da exportação mais próxima (`memcmp` pode ser `memcpy`).

## Como medir
- `tools/teste_jogo/medir.sh ritmo [PISTA] [TRECHOS]`: vsyncs/s de cada segundo, memória e foto (9 trechos = ~65 s).
- `tools/teste_jogo/medir.sh lento [PISTA]`: funções quentes só nos segundos abaixo de 58,5.
- O piloto automático só acelera e vira de um lado para o outro; não cobre a pista toda, e o resultado varia um pouco entre corridas.

## Como testar
`tools/teste_jogo/jogo.sh` (Git Bash) controla o jogo sem controle físico:
`montar` (depois de compilar), `corrida [N]` (0 = `True Grits`, 1 = `Flip Out`), `segurar 4000`, `foto arq.png`, `log`, `fechar`.
Usa `%LOCALAPPDATA%\rumble-teste`, com memory card próprio. **Não apagar essa pasta com `rm -rf`:** `DATA` e `MODULES` são junções para `disc/`.

Build (nesta ordem): `cmake --build PS2Recomp/build --target ps2_runtime -j 8` e depois
`cmake --build recomp/build --target rumble_recomp -j 8`.
`recomp/build` usa `CMAKE_CXX_FLAGS_RELEASE=-O2 -DNDEBUG` (antes `-O1`); ao recriar a pasta, passar essa opção.

`tools/testes_runtime.sh` compila e roda todas as suítes (~1 min). Esperado: as 5 do IOP com saída 0 e `ps2x_tests` com 549 de 554. O `ctest` do cache do GS dá 43 de 45 (`alias_lanes` e `physical_tag_aliases` já falhavam antes da Correção #21).
As 5 falhas são conhecidas: 3 `sceGsExecLoadImage`, `CT32 raster writes alias` e `IPU init executes its guest helper` (exige um endereço de outro jogo, removido de propósito).

Depois de mexer em `PS2Recomp/` (pasta fora do git), atualizar o patch:
`git -C PS2Recomp add -N <arquivos novos>` e
`git -C PS2Recomp diff --binary --output=../patches/ps2recomp-5f8756a.patch`.

## Pendências menores
- Pontos brancos no vidro do carro.
- Carros sobrepostos na largada (`Tiberius`): não reavaliado depois da correção da física.
- `L1`/`L2` (power-ups) e `R2` (manobras) não testados.
- Vibração: `scePadSetActDirect` só responde sucesso.
