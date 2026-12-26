# Estado atual

Atualizado em 26/12/2026. O que foi feito, em ordem, está em `HISTORICO.md`; como compilar do zero, em `docs/COMPILAR.md`.
O caminho ativo é a recompilação estática. A decompilação antiga está pausada (`docs/decomp/`, `progresso/`).

## Onde estamos
- Corrida jogável, com som: música, menus, motor e buzina. O `AUDIO.IRX` real roda no emulador de IOP.
- O usuário jogou 8 min na `True Grits` e na `Flip Out` depois da Correção #20 e ainda notou desacelerações no som em partes das pistas. A Correção #21 atacou isso; falta ele testar de novo.
- **Travamento único na `Flip Out` (22/12):** aconteceu uma vez, não foi reproduzido, e o usuário decidiu encerrar o assunto. Reabrir só se travar de novo; ver "Travamento".
- Os números antigos (57,7 e 56,7) vieram de um carro quase parado na parede e **não valem como corrida real**. Números com o piloto novo em "Desempenho".
- Vídeos `.FLM` tocam com som (Correção #24); ver "Vídeos".
- Sem reverb. Vibração por XInput (`ps2_rumble.cpp`): o jogo manda os comandos (`PS2X_RUMBLE_TRACE=1` mostra), falta conferir num controle físico.
- **Beta (26/12):** `tools/montar_beta.sh` monta `build/beta`, que abre com dois cliques (F11: tela cheia; log em `rumble_log.txt`). Só para uso próprio.
- **Alpha 0.1 (26/12):** `tools/instalador/montar_instalador.py` faz o instalador público (81 MB). O `.exe` do jogo contém código traduzido dele e não pode ser distribuído; por isso o instalador leva um Clang reduzido, o tradutor e o runtime, e monta o jogo no PC do testador a partir da imagem dele (151 s aqui). O empacotador aborta se achar arquivo do jogo ou caminho pessoal. Teste sem janela: `instalador.exe /auto IMAGEM PASTA` (pelo PowerShell; o Git Bash estraga o `/auto`).
- **Tela cheia:** a janela é 1 pixel mais alta que o monitor de propósito. No tamanho exato (`ToggleBorderlessWindowed` da raylib), o driver AMD caiu para 1,4 quadro/s.

## Ao retomar
0. Se o usuário relatar outro travamento, ler `recomp/build/travamento.txt`, `travamento_ram.bin` (jogo) e `travamento_iop.bin` (som) antes de qualquer teste: a próxima execução pode sobrescrevê-los.
1. Perguntar ao usuário como ficou o som na `True Grits` (estrada com silos) e na `Flip Out` (galpão com ventiladores) depois das Correções #21 e #25.
2. Se ainda houver quedas: `medir.sh ritmo` e `medir.sh lento` (abaixo) na pista citada e atacar as funções quentes (ver "Desempenho").
3. As 15 pistas foram liberadas no save do usuário em 22/12 (ver "Pistas"). Falta combinar a próxima tarefa: bugs gráficos, reverb, vibração ou mais desempenho.

## Pistas
- Liberação em memória: um byte por pista em `0x2287AE + local*2 + pista`; no save, 16 bytes a partir de `0x86`. Locais: DA, MA, MP, BB, BL, SE, JT e DA de novo (`DA3`, `DA4`). A `DA4` não existe no disco e ficou fechada.
- Ainda no save: carros em `0x1A` (36 × 3 bytes), copas em `0x96 + 14*i` (13), `PAYOFF` em `0x18`, última pista escolhida em `0x17D`, somas de verificação em `0x2540` (`0x18BB10` grava, `0x18C360` confere).
- O jogo tem senhas (`0x1A5010`): uma abre tudo (`0x186FC0`), outras abrem até certa copa (`0x1870C0`) ou um carro.
- `tools/teste_jogo/liberar_pistas.py` abre só as pistas. Cópia do save anterior: `disc/saves_guardados/mc0_original_2026-12-22`.
- **Medido com `medir.sh pistas`** (22/12, 2 trechos de 16 s no começo de cada pista, todas na mesma sessão): nenhuma travou nem perdeu comando de som, e nada de errado nas 2 fotos de cada uma. Médias de 58,6 a 60,0 vsyncs/s.
  - Única queda prolongada: `Touch and Go`, nós 29 a 43 (terminal do aeroporto), 5 s abaixo de 58 (pior 52,9). Explicada e reduzida na Correção #25; ver "Desempenho".
  - Quedas de 1 s até 53 no início do trecho aparecem em várias pistas e coincidem com o piloto procurando a memória do jogo; provavelmente são do teste.
  - A memória ia de 214 MB na 1ª pista a 272 MB na 15ª (pico 275), e crescia até repetindo a mesma pista (201,7 → 242,8 em 7 corridas). Corrigido na #25: agora vai de 195 a cerca de 220 MB e, da 6ª pista em diante, oscila entre 210 e 224 (pico 231).
  - Na repetição depois da #25, com o Chrome do usuário gastando 1 núcleo, nenhuma pista travou nem perdeu som, mas os vsyncs/s dessa rodada não servem de referência. Nas pistas 11 a 14 a janela estava minimizada: sem fotos e quase sem números.
- **2 jogadores (26/12):** a corrida funciona; em `True Grits` cai para 42–52 vsyncs/s nos trechos pesados. No teste, o segundo controle vem de `RUMBLE_PAD2=arquivo`.
- **Stunt Challenge e Showdown (26/12):** vão até o resultado sem travar.

## Travamento
Encerrado por decisão do usuário (22/12/2026). As notas ficam para o caso de voltar a acontecer, em qualquer pista.
- **Vigia:** se nenhum pacote GIF chega por 4 s, `StallRecorder` (`ps2_runtime.cpp`) grava os três arquivos ao lado do executável e imprime `[stall]`. Uma pausa longa legítima sem desenho também o dispara.
- **O que se sabe:** com um atraso artificial de 60.000 ciclos do IOP na entrega dos comandos de som, o jogo trava no carregamento, em `0x1AB880`, com o driver em laço eterno em `0x90A0` do `AUDIO.IRX`. Não está provado que o travamento do usuário seja esse.
- **Por que esse laço é eterno:** antes de responder, o driver (`0x9054`) lê uma só vez se a resposta anterior foi confirmada (`0x12810`). Se não foi, nunca relê. Isso exige duas respostas seguidas, por um despertar a mais da thread; acontece uma vez a cada início do jogo, com folga de só 331 ciclos.
- **Descartado:** corte de rotinas do driver por limite de instruções (máximo de 1.224 em 100.000); pedidos de fluxo saindo de interrupções; atraso variável de até 2.000 ciclos durante a corrida.
- **Corrigido no caminho (Correção #22):** interrupções do IOP entravam umas dentro das outras.
- **Corrigido no caminho (Correção #23):** o agendador do EE ignorava `di`/`ei` e trocava de thread no meio de um tratador. A confirmação de som (`0x1ABD80`) chama o `free` do jogo (`0x121230`), que usa a mesma tabela do `malloc` (`0x120E60`), protegida por `di`. **Não está provado que seja a causa:** em ~5 min de `Flip Out` e 45 s de `True Grits`, `held_irqs` (linha `[perf]`) ficou em 0. Depois apareceu `held_irqs=22` em um log de teste, então a situação ocorre de fato, embora raramente.
- **O laço de `0x90A0` só é alcançável no início:** o despertar extra vem de um comando que chega antes do primeiro `SleepThread` do driver. Em corrida o protocolo é um a um (cada lado só envia depois da confirmação), então esse laço não explica um travamento no meio da pista.
- **Revisado sem achar defeito:** ordem das travas da `GIFThread` e da `GSThread`.
- **Comando de som perdido:** `dispatchSifCommand` agora avisa no log (`[SIF] LOST`) quando descarta um; um só bastaria para parar o som e o jogo. Nenhum aviso apareceu nos testes dos vídeos.
- Jogo: `0x1AB860` espera a resposta (`gp+0x1AEC`), `0x1ABA00` envia o lote (espera `gp+0x1FE8`), `0x1ABD80` recebe. Filas de 8 posições em `gp+0x3110` (jogo) e `0x169B0` (driver).

## Jogo: endereços úteis (`gp` = `0x1F16F0`)
- Carro do jogador em `[gp+0xBB0]`: `+0x30` direção, `+0x40` posição, `+0x134/5` power-ups guardados, `+0xEC` dados físicos, `+0x158` estado do piloto.
- Nitro de manobra: `0x175F20(carro, pontos)`. Dados físicos: `+0xA28` pontos e `+0xA3C` contagem até o prêmio.
- Linha de corrida da IA: `[gp+0x1050]`, nós de 0x20 bytes: posição em `+4`, largura em `+0x10` (0,5 a 2), até 2 sucessores em `+0x14`, marcas em `+0x18` (`0x10` parece ser rampa).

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
- Pacotes que mexem em `SIGNAL`/`FINISH`/`LABEL`/`DISPFB` e a maioria das outras chamadas ao `GS` esperam a fila de pacotes esvaziar. A captura do quadro no vblank, as leituras de `queueLocalToHostRead` e os registradores de `writeRegisters` vão na fila, em ordem. `PS2X_GIF_ASYNC=0` desliga a thread.
- **`Touch and Go`, nós 29 a 43:** no fim de cada quadro `0x1BCF10` lê a profundidade em volta do sol (8×5 pixels, uma vez por jogador, 2 por quadro mesmo com um só), para apagar o brilho da lente. A EE parava até o GS terminar tudo. O resultado só é usado por `0x1BD2E0`, no quadro seguinte; agora a espera acontece lá (`rumble_overrides.cpp`, `deferred_store_image.h`), com os mesmos dados. O que resta ali é trabalho real da EE (95%): VU1, `UNPACK`, IOP.
  - 4 pares alternados, com o Chrome gastando 1 núcleo: pior segundo de 45,7–46,9 para 49,9–50,9; segundos abaixo de 58 de 8–10 para 4–5. Sem carga externa: pior de 50,9–54,9 para 55,7–57,9.
- **Power-ups:** nenhum sozinho derruba a corrida. Isolados por 13 s cada na `Flip Out` (`--blocos 13 --ritmo 1`), o pior segundo foi 48,8 no tipo 3 (no meio do pelotão), 56,9 no 2, ~57,7 nos 0 e 1, e 59,7 ou mais nos outros. As quedas maiores vêm de vários efeitos sobrepostos perto dos rivais: triângulos transparentes grandes, com poucas texturas T4 pequenas (~200 Mpixels/s). Não é `TEXFLUSH` nem leitura do GS.
  - Texturas muito usadas em um lote agora são decodificadas antes (`DecodePendingTextures`) e os desenhistas usam AVX quando existe. Nas gravações desses momentos: 14,8 → 13,1 e 17,1 → 13,8 ms por vblank (o limite é 16,7), com imagem idêntica bit a bit. Ainda há quedas nesse exagero.
  - O pior segundo de `--poderes` varia muito entre corridas iguais (21 a 51); para comparar versões, usar uma gravação com `gs_replay`.
- **Fumaça na escolha de carros (26/12):** caía até 24 quadros/s com 2 jogadores. O recorte do jogo vai até a linha 224 (a tela acaba na 223), onde a cor encosta na memória de profundidade; por isso cada triângulo era desenhado sozinho, numa thread só. `GSCpuBackend::QueuePrimitive` agora tira essa linha do recorte quando o desenho não chega nela. Na gravação do pico: 12,6 → 8,6 ms por vblank, com o mesmo hash. Na tela: pior segundo de 24 → 55 com 2 jogadores.
- **`game_fps` e `longest_frame` na linha `[perf]`:** imagens novas por segundo e o maior intervalo, em vblanks. `guest_vps` fica em 60 mesmo quando o jogo perde quadros: as medidas mais antigas, só com ele, podem esconder quedas.
- **Parte serial do GS (26/12):** depois da fumaça, os triângulos já se dividem bem; de 4 para 8 threads o ganho é de ~3%, porque os ajudantes esperam (~55% do tempo) a thread que enfileira. Aliviado: recorte guardado por estado, `spanMask` por palavras, paletas de 4 bits expandidas uma vez, sem contadores de log por vértice (`PS2X_GS_TRACE_LOGS` os traz de volta). Gravações do menu: 8,65 → 8,0 e 8,4 → 7,7 ms por vblank, mesmo hash. Espera ativa nas threads não ajudou.
- **Menu com 1 jogador:** às vezes um quadro dura 2 vblanks ao trocar de carro, com EE e GS abaixo de 60% de uso; causa desconhecida. `perfil_lento.py` (agora por `game_fps`) pausa as threads e cria quedas próprias: confirme sem ele.
- **Protótipo do GS na GPU (26/12), só nas gravações, desligado no jogo:** `gs_gpu_raster.cpp` desenha os lotes do `GSCpuBackend` com um compute shader (OpenGL 4.5) sobre os 4 MB de memória do GS em um buffer. `gs_gpu_replay ARQ.gsr` compara com a CPU. Nas duas gravações do menu de carros com 2 jogadores os 4 MB ficam idênticos nos 40 vblanks (um erro proposital no filtro é acusado: 10% dos pixels).
  - Na E9173: 6,5–6,7 ms por vblank só da placa e ~10 ms ao todo (preparação na CPU + espera), contra 7,7–8,0 da CPU com todas as threads. A preparação usa uma thread só.
  - Falta: mostrar a imagem sem trazê-la de volta, rodar dentro do jogo (contexto OpenGL na thread do GS), leituras do jogo (sol), corridas, resolução maior.
- Próximos alvos: preenchimento transparente no GS (os 4 núcleos já saturam); VU1, `UNPACK` e IOP na EE.
- Medido com `piloto.py` (vsyncs/s por segundo, 60 = velocidade real):
  - `Flip Out`, corrida inteira com 139 nitros forçados: pior 57,6, média 60,0, sem travar.
  - `True Grits`, 60 s comuns: pior 51,9, 8 segundos abaixo de 58, média 59,4.
  - `Flip Out` com um power-up por segundo (exagero proposital): pior 26,6, média 55,6 (antes da #25).
- Outras pistas: ver "Pistas". Ainda não medido: 2 jogadores.
- `PS2X_PERF_INTERVAL=1` mede a cada segundo: médias de 5 s escondem as quedas que se ouvem.
- `tools/teste_jogo/perfil.py` amostra as threads e lista as funções quentes. Atenção: funções internas das DLLs aparecem com o nome da exportação mais próxima (`memcmp` pode ser `memcpy`).

## Como medir
- **Piloto (26/12):** segue a linha contínua, freia antes das curvas e, nas bifurcações, prefere o caminho largo e sem rampa. Medidas de antes dessa data vêm do piloto antigo, mais lento: não comparar. `--rastro ARQ` grava o percurso para achar onde ele bate.
- `CLASSE=2 CARRO=5` larga com o `Tiberius` Elite (o save de teste precisa de `liberar_pistas.py SAVE --carros`).
- `tools/teste_jogo/medir.sh ritmo [PISTA] [SEGUNDOS] [opções]`: `piloto.py` corre seguindo a linha da IA e mostra os segundos ruins com a posição. Opções: `--nitro` (prêmio de manobra pelo caminho real), `--poderes`, `--manobras`, `--ritmo S`.
- `tools/teste_jogo/medir.sh lento [PISTA] [SEGUNDOS] [opções]`: a mesma corrida com o piloto, e as funções quentes só nos segundos abaixo de 58,5 (`VPS=` muda o limite). No fim, lista as esperas de cada thread com quem as pediu.
- `tools/teste_jogo/medir.sh pistas [N...]`: corrida curta e memória em cada pista; repetir o número repete a pista. `HEAP=1` grava no log quais tamanhos de bloco cresceram (`[heap+]`).
- `tools/teste_jogo/memoria.py`: memória privada, residente e pico do jogo aberto (`--cada S`, `--regioes`).
- `piloto.py --blocos S`: um tipo de power-up por vez. `--gravar V`: grava os comandos do GS (`gs_N.gsr`) quando a velocidade cai abaixo de V; a própria gravação causa ~1 s de queda.
- `build/rumble-teste/gs_replay.exe ARQ.gsr [PASSADAS] [THREADS]`: redesenha a gravação sem o jogo; mostra ms por vblank e um hash da VRAM. O hash não pode mudar em uma otimização. Ficou guardada `gravacoes/poderes_2.gsr` (137 MB): hash `48c22b78ab1274b8`, mediana de 13,8 ms.
- **Fechar outros programas antes de medir.** Um vídeo no Chrome tira 1 núcleo de 4 e sozinho derruba várias pistas para 45–55. Se não der, alternar a versão antiga e a nova.
- O piloto pode ficar preso numa parede sem se reposicionar (visto na `Flip Out`, 3ª volta: `reposicionou 0x`, 000 MPH). Conferir a foto final antes de usar a média.
- `--nitro` e `--poderes` escrevem na memória do jogo de teste; servem para forçar situações, não para medir uma corrida comum.

## Como testar
`tools/teste_jogo/jogo.sh` (Git Bash) controla o jogo sem controle físico:
`montar` (depois de compilar), `menu`, `corrida [N]` (0 = `True Grits`, 1 = `Flip Out`), `segurar 4000`, `foto arq.png`, `log`, `fechar`.
Usa `build/rumble-teste` (dentro do projeto, fora do git), com memory card próprio. **Não apagar essa pasta com `rm -rf`:** `DATA` e `MODULES` são junções para `disc/`.

Build (nesta ordem): `cmake --build PS2Recomp/build --target ps2_runtime -j 8` e depois
`cmake --build recomp/build --target rumble_recomp -j 8`.
`recomp/build` usa `CMAKE_CXX_FLAGS_RELEASE=-O2 -DNDEBUG` (antes `-O1`); ao recriar a pasta, passar essa opção.

`tools/testes_runtime.sh` compila e roda todas as suítes (~1 min). Esperado: as 5 do IOP com saída 0 e `ps2x_tests` com 553 de 558. O `ctest` do cache do GS dá 43 de 45 (`alias_lanes` e `physical_tag_aliases` já falhavam antes da Correção #21).
As 5 falhas são conhecidas: 3 `sceGsExecLoadImage`, `CT32 raster writes alias` e `IPU init executes its guest helper` (exige um endereço de outro jogo, removido de propósito).

Depois de mexer em `PS2Recomp/` (pasta fora do git), atualizar o patch:
`git -C PS2Recomp add -N .` (sem isso, num clone novo o patch perde os arquivos que nós criamos) e
`git -C PS2Recomp diff --binary --output=../patches/ps2recomp-5f8756a.patch`.

## Pendências menores
- Corte pequeno à esquerda do rodapé na seleção de veículos para 2 jogadores (`"enu"`): conferir `DISPLAY1`, `scissor` e o deslocamento em X.
- `sub_001D7BB0` foi estendida demais pelo analisador (deveria terminar em `0x1D7BB8`): gera 3,7 MB de C++ à toa e 2.430 avisos. Um CSV do Ghidra resolve.
- Pontos brancos no vidro do carro.
- Carros sobrepostos na largada (`Tiberius`): não reavaliado depois da correção da física.
- Uma foto durante um nitro saiu escura e com imagem dupla (`Flip Out`, volta 3); não se sabe se é o efeito do jogo.
