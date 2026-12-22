# Estado: som, vídeos e liberação das pistas concluídos

Atualizado em 22/12/2026, no branch `recomp-estatica` (nada enviado ao GitHub).
Histórico completo das correções em `PROGRESSO.md`. O caminho ativo é a recompilação
estática; `progresso/RETOMAR.txt` e o cabeçalho de `PROGRESSO.txt` ainda falam da
decompilação antiga, que está pausada.

## Onde estamos
- Corrida jogável, com som: música, menus, motor e buzina. O `AUDIO.IRX` real roda no emulador de IOP.
- O usuário jogou 8 min na `True Grits` e na `Flip Out` depois da Correção #20 e ainda notou desacelerações no som em partes das pistas. A Correção #21 atacou isso; falta ele testar de novo.
- **Travamento em aberto (22/12, `Flip Out`):** o jogo congelou logo depois de um nitro de manobra, com o som preso tocando. Ainda não foi reproduzido nem explicado; ver "Travamento".
- Os números antigos (57,7 e 56,7) vieram de um carro quase parado na parede e **não valem como corrida real**. Números com o piloto novo em "Desempenho".
- Vídeos `.FLM` tocam com som (Correção #24); ver "Vídeos".
- Sem reverb, sem vibração.

## Ao retomar
0. Se o usuário relatar outro travamento, ler `recomp/build/travamento.txt`, `travamento_ram.bin` (jogo) e `travamento_iop.bin` (som) antes de qualquer teste: a próxima execução pode sobrescrevê-los.
1. Perguntar ao usuário como ficou o som na `True Grits` (estrada com silos) e na `Flip Out` (galpão com ventiladores) depois da Correção #21. Os prints dele ficam em `uma pasta local`.
2. Se ainda houver quedas: `medir.sh ritmo` e `medir.sh lento` (abaixo) na pista citada e atacar as funções quentes (ver "Desempenho").
3. As 15 pistas foram liberadas no save do usuário em 22/12 (ver "Pistas"). Falta combinar a próxima tarefa: bugs gráficos, travamento da `Flip Out` ou desempenho.

## Pistas
- Liberação em memória: um byte por pista em `0x2287AE + local*2 + pista`; no save, 16 bytes a partir de `0x86`. Locais: DA, MA, MP, BB, BL, SE, JT e DA de novo (`DA3`, `DA4`). A `DA4` não existe no disco e ficou fechada.
- Ainda no save: carros em `0x1A` (36 × 3 bytes), copas em `0x96 + 14*i` (13), `PAYOFF` em `0x18`, última pista escolhida em `0x17D`, somas de verificação em `0x2540` (`0x18BB10` grava, `0x18C360` confere).
- O jogo tem senhas (`0x1A5010`): uma abre tudo (`0x186FC0`), outras abrem até certa copa (`0x1870C0`) ou um carro.
- `tools/teste_jogo/liberar_pistas.py` abre só as pistas. Cópia do save anterior: `disc/saves_guardados/mc0_original_2026-12-22`.
- **Medido com `medir.sh pistas`** (22/12, 2 trechos de 16 s no começo de cada pista, todas na mesma sessão): nenhuma travou nem perdeu comando de som, e nada de errado nas 2 fotos de cada uma. Médias de 58,6 a 60,0 vsyncs/s.
  - Única queda prolongada: `Touch and Go`, nós 29 a 43 da pista, 5 s abaixo de 58 (pior 52,9).
  - Quedas de 1 s até 53 no início do trecho aparecem em várias pistas e coincidem com o piloto procurando a memória do jogo; provavelmente são do teste.
  - A memória do jogo foi de 214 MB na 1ª pista a 272 MB na 15ª, com pico de 275. Não investigado.
- Ainda não testado: pistas inteiras, campeonatos e 2 jogadores.

## Travamento
- **Vigia:** se nenhum pacote GIF chega por 4 s, `StallRecorder` (`ps2_runtime.cpp`) grava os três arquivos ao lado do executável e imprime `[stall]`. Uma pausa longa legítima sem desenho também o dispara.
- **O que se sabe:** com um atraso artificial de 60.000 ciclos do IOP na entrega dos comandos de som, o jogo trava no carregamento, em `0x1AB880`, com o driver em laço eterno em `0x90A0` do `AUDIO.IRX`. Não está provado que o travamento do usuário seja esse.
- **Por que esse laço é eterno:** antes de responder, o driver (`0x9054`) lê uma só vez se a resposta anterior foi confirmada (`0x12810`). Se não foi, nunca relê. Isso exige duas respostas seguidas, por um despertar a mais da thread; acontece uma vez a cada início do jogo, com folga de só 331 ciclos.
- **Descartado:** corte de rotinas do driver por limite de instruções (máximo de 1.224 em 100.000); pedidos de fluxo saindo de interrupções; atraso variável de até 2.000 ciclos durante a corrida.
- **Corrigido no caminho (Correção #22):** interrupções do IOP entravam umas dentro das outras.
- **Corrigido no caminho (Correção #23):** o agendador do EE ignorava `di`/`ei` e trocava de thread no meio de um tratador. A confirmação de som (`0x1ABD80`) chama o `free` do jogo (`0x121230`), que usa a mesma tabela do `malloc` (`0x120E60`), protegida por `di`. **Não está provado que seja a causa:** em ~5 min de `Flip Out` e 45 s de `True Grits`, `held_irqs` (linha `[perf]`) ficou em 0, ou seja, a situação não ocorreu.
- **O laço de `0x90A0` só é alcançável no início:** o despertar extra vem de um comando que chega antes do primeiro `SleepThread` do driver. Em corrida o protocolo é um a um (cada lado só envia depois da confirmação), então esse laço não explica um travamento no meio da pista.
- **Revisado sem achar defeito:** ordem das travas da `GIFThread` e da `GSThread`.
- **Comando de som perdido:** `dispatchSifCommand` agora avisa no log (`[SIF] LOST`) quando descarta um; um só bastaria para parar o som e o jogo. Nenhum aviso apareceu nos testes dos vídeos.
- Jogo: `0x1AB860` espera a resposta (`gp+0x1AEC`), `0x1ABA00` envia o lote (espera `gp+0x1FE8`), `0x1ABD80` recebe. Filas de 8 posições em `gp+0x3110` (jogo) e `0x169B0` (driver).

## Jogo: endereços úteis (`gp` = `0x1F16F0`)
- Carro do jogador em `[gp+0xBB0]`: `+0x30` direção, `+0x40` posição, `+0x134/5` power-ups guardados, `+0xEC` dados físicos, `+0x158` estado do piloto.
- Nitro de manobra: `0x175F20(carro, pontos)`. Dados físicos: `+0xA28` pontos e `+0xA3C` contagem até o prêmio.
- Linha de corrida da IA: `[gp+0x1050]`, nós de 0x20 bytes.

## Som: como funciona
- Jogo e driver trocam SREGs (`0x1E`/`0x1F`: endereço e tamanho do buffer) e depois comandos SIF `0` de 64 bytes, com confirmação (`+0x1C`: 2 = dados, 3 = confirmação; `+0x1D`: tipo; `+0x1E`: posição na fila).
- Jogo → IOP: `sceSifSendCmd` (`Kernel/Stubs/SIF.cpp`) → `IopSubsystem::sendSifCommand` → fila no `iop_emulator.cpp` → `IopRpcBridge::deliverCommand`.
- IOP → jogo: `dispatchSifCmdImport` 12/13 → `dispatchSifCommand`. O comando `0x80000001` grava o SREG direto.
- Os handlers de vblank do IOP (`vblank:8/9`) são chamados: o driver tira deles o seu relógio.
- `recomp/rumble_overrides.cpp` liga `0x10B630`, `0x10B648`, `0x10BB50` e `0x107450` (`sceMpegDelete`) às versões do runtime. Não resta nenhum desvio, a não ser que o runtime seja compilado sem FFmpeg (aí os vídeos são pulados).
- Heap do jogo: o limite passou de `0x1F00000` para `0x1FC0000`. Antes o jogo encolhia o pool principal até ocupar tudo e o buffer de som não cabia; era o antigo "esgotamento do `guestMalloc`". Os pools internos do runtime foram para `0x80000`–`0xB1000`, área do kernel do PS2.
- Abaixo de 60 vsyncs/s, `Spu2TimeStretcher` (`ps2_audio_stream.cpp`) alonga o som sem mudar o tom, até metade da velocidade. Quedas de ~1 s são absorvidas pela reserva (125 ms) antes de alongar.

Diagnóstico (variáveis de ambiente):
- `PS2X_SIF_TRACE=40`: imprime os primeiros 40 comandos SIF.
- `PS2X_AUDIO_CAPTURE=arq.wav`: mixagem do SPU2. `PS2X_AUDIO_HOST_CAPTURE=arq.raw`: o que vai para a placa (s16le, estéreo, 48 kHz).
- `PS2X_PERF_LOG=1`: vsyncs/s e cortes de áudio (`audio_underruns`) a cada 5 s.

## Som: o que falta
- Reverb: o driver chama `sceSdSetEffectAttr` (`libsd:23`), mas `iop_spu2.cpp` não emula o efeito. Não foi verificado quais pistas o usam.

## Vídeos (`.FLM`)
- O runtime usa o FFmpeg (`PS2X_ENABLE_FFMPEG=ON`), que o CMake baixa para `PS2Recomp/build/ThirdParty`. `recomp/CMakeLists.txt` lê essa opção do cache do runtime e copia as DLLs para junto do jogo: sem elas o executável não abre.
- Quem toca é `0x1B9420(caminho, função de pular, dado, opções)`: `EAGAMES` e `INTRO` na abertura (`0x183750`); `INTRO`, `CREDITS` e `PAYOFF` em `0x19B7D0`. O jogo não deixa pular a `EAGAMES`.
- `sceMpegGetPicture` pede dados ao jogo (`0x1B7D10`), que entrega um bloco `MPG2` por `sceMpegAddBs`. A biblioteca original arredonda o tamanho para `(n + 19) & ~15`; sem isso a imagem se corrompe.
- O log mostra `[MPEG] movie started` e `movie ended`, com quadros e vsyncs (o normal são 2 vsyncs por quadro).
- Os blocos `VAGM` têm metade esquerda e metade direita, a 22.050 Hz.
- `RUMBLE_FILME=PAYOFF.FLM jogo.sh abrir` toca outro vídeo no lugar da `INTRO`, só no executável de teste.
- Pendências menores: o último quadro de cada vídeo não aparece; ~0,5 s de lentidão no começo da `INTRO`, com a tela ainda preta (causa não encontrada).

## Desempenho
- Threads: EE (jogo, VU1, IOP) → `GIFThread` (decodifica pacotes, `GS::setAsyncPackets`) → `GSThread` (prepara os lotes) → desenhistas.
- Pacotes que mexem em `SIGNAL`/`FINISH`/`LABEL`/`DISPFB` e qualquer outra chamada ao `GS` esperam a fila de pacotes esvaziar. A captura do quadro no vblank vai como marcador na fila. `PS2X_GIF_ASYNC=0` desliga a thread.
- Nos trechos pesados, EE e GS ficam perto de 90%. Próximos alvos: `QueuePrimitive`/`SubmitUnlocked` no GS; VU1 e IOP no EE.
- Medido com `piloto.py` (vsyncs/s por segundo, 60 = velocidade real):
  - `Flip Out`, corrida inteira com 139 nitros forçados: pior 57,6, média 60,0, sem travar.
  - `True Grits`, 60 s comuns: pior 51,9, 8 segundos abaixo de 58, média 59,4.
  - `Flip Out` com um power-up por segundo (exagero proposital): pior 26,6, média 55,6. Falta descobrir qual power-up pesa.
- Outras pistas: ver "Pistas". Ainda não medido: 2 jogadores.
- `PS2X_PERF_INTERVAL=1` mede a cada segundo: médias de 5 s escondem as quedas que se ouvem.
- `tools/teste_jogo/perfil.py` amostra as threads e lista as funções quentes. Atenção: funções internas das DLLs aparecem com o nome da exportação mais próxima (`memcmp` pode ser `memcpy`).

## Como medir
- `tools/teste_jogo/medir.sh ritmo [PISTA] [SEGUNDOS] [opções]`: `piloto.py` corre seguindo a linha da IA e mostra os segundos ruins com a posição. Opções: `--nitro` (prêmio de manobra pelo caminho real), `--poderes`, `--manobras`, `--ritmo S`.
- `tools/teste_jogo/medir.sh lento [PISTA]`: funções quentes só nos segundos abaixo de 58,5.
- O piloto pode ficar preso numa parede sem se reposicionar (visto na `Flip Out`, 3ª volta: `reposicionou 0x`, 000 MPH). Conferir a foto final antes de usar a média.
- `medir.sh lento` ainda usa o piloto antigo, que só acelera e vira de um lado para o outro.
- `--nitro` e `--poderes` escrevem na memória do jogo de teste; servem para forçar situações, não para medir uma corrida comum.

## Como testar
`tools/teste_jogo/jogo.sh` (Git Bash) controla o jogo sem controle físico:
`montar` (depois de compilar), `menu`, `corrida [N]` (0 = `True Grits`, 1 = `Flip Out`), `segurar 4000`, `foto arq.png`, `log`, `fechar`.
Usa `build/rumble-teste` (dentro do projeto, fora do git), com memory card próprio. **Não apagar essa pasta com `rm -rf`:** `DATA` e `MODULES` são junções para `disc/`.

Build (nesta ordem): `cmake --build PS2Recomp/build --target ps2_runtime -j 8` e depois
`cmake --build recomp/build --target rumble_recomp -j 8`.
`recomp/build` usa `CMAKE_CXX_FLAGS_RELEASE=-O2 -DNDEBUG` (antes `-O1`); ao recriar a pasta, passar essa opção.

`tools/testes_runtime.sh` compila e roda todas as suítes (~1 min). Esperado: as 5 do IOP com saída 0 e `ps2x_tests` com 552 de 557. O `ctest` do cache do GS dá 43 de 45 (`alias_lanes` e `physical_tag_aliases` já falhavam antes da Correção #21).
As 5 falhas são conhecidas: 3 `sceGsExecLoadImage`, `CT32 raster writes alias` e `IPU init executes its guest helper` (exige um endereço de outro jogo, removido de propósito).

Depois de mexer em `PS2Recomp/` (pasta fora do git), atualizar o patch:
`git -C PS2Recomp add -N <arquivos novos>` e
`git -C PS2Recomp diff --binary --output=../patches/ps2recomp-5f8756a.patch`.

## Pendências menores
- Pontos brancos no vidro do carro.
- Carros sobrepostos na largada (`Tiberius`): não reavaliado depois da correção da física.
- Uma foto durante um nitro saiu escura e com imagem dupla (`Flip Out`, volta 3); não se sabe se é o efeito do jogo.
- Vibração: `scePadSetActDirect` só responde sucesso.
