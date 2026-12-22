# Progresso da Recompilação Estática — Rumble Racing (PS2, SLUS-201.74)

Base técnica: **PS2Recomp** (commit `5f8756a`) compilado no Windows x86_64 com **Anvil** (Clang 23.1.6, CMake 4.5.0, Ninja 1.13.2).

## Estado Atual (Resumo para Retomar — 21/12/2026)
- **O que JÁ funciona (nativo Windows x86_64, `recomp\build\rumble_recomp.exe`):**
  - Boot completo, tela de Memory Card com fontes nítidas, tela de carregamento `FE.LSC;1`, **Menu Principal**, **seleção de veículos 2P**, **1 Player funcionando** (controle na porta 0; porta 1 só lê 2º gamepad) e **corridas 3D jogáveis** (testadas `Purple Haze` e `Tiberius` com céu, iluminação, 8 carros, HUD, minimapa, velocímetro e contagem `3..2..1..GO!!!`).
  - Todas as 15 correções estão documentadas abaixo (#1 a #15).
  - Builds otimizados em `Release`, sem logs agressivos (`PS2X_ENABLE_RUNTIME_LOGS=OFF`, `PS2X_ENABLE_AGRESSIVE_LOGS=OFF`, sem `PS2_FUNCTION_LOG_TRACKER`).
- **Desempenho medido (largada da `True Grits`, acelerando, vsyncs/s do `[vustats]`):**
  - Antes: **~4 FPS** → VU1 novo (Correção #14): **~7,7 FPS** → VU1 + GS novos (Correção #15): **~12,6 FPS** → VU1 recompilado (Correção #16): **~34 vsyncs/s** (velocidade real do jogo = 60; medido com outro processo dividindo a CPU). Com a física corrigida: 34–49 vsyncs/s dirigindo, conforme o trecho.
  - VU1: ~195 → **~32 ns por ciclo** em replay isolado; na corrida, `~4,2M` → **`~19,5M cycles/s`**.
  - VU1 agora: `vu1Busy=~40%` (inclui a entrega dos pacotes GIF, feita na mesma thread), `interpreted=0`; `gs-thread` ~36% ociosa.
- **Comandos rápidos:**
  - Build (sempre `ps2_runtime` primeiro!):
    `cmake --build PS2Recomp\build --target ps2_runtime -j 8; if ($LASTEXITCODE -eq 0) { cmake --build recomp\build --target rumble_recomp -j 8 }`
  - Rodar normal:
    `.\recomp\build\rumble_recomp.exe disc\SLUS_201.74`
  - Rodar com métricas (`[gsstats]` + `[vustats]`):
    `$env:PS2X_GS_STATS=1; .\recomp\build\rumble_recomp.exe disc\SLUS_201.74 1> recomp\live_out.log 2> recomp\live_err.log`
- **Arquivos modificados em `PS2Recomp/` (salvos em `patches/ps2recomp-5f8756a.patch`; aplicar com `git apply` sobre o commit `5f8756a`):**
  - `ps2xRuntime/include/runtime/ps2_vu1.h` e `ps2xRuntime/src/lib/vu/*` (Correções #13 e #14 + `[vustats]` sob `PS2X_GS_STATS=1`)
  - `ps2xRuntime/include/runtime/gs/{gs_cpu_backend,gs_texture_page_cache,ps2_gs_memory}.h` e `ps2xRuntime/src/lib/gs/{gs_cpu_backend,ps2_gs_memory}.cpp` (Correção #15)
  - `ps2xRuntime/include/runtime/ps2_vu1_recompiled.h` e `ps2xRuntime/src/lib/vu/ps2_vu1_recompiled.cpp` (Correção #16)
  - `ps2xRuntime/include/ps2_runtime_macros.h` e `ps2xTest/src/ps2_float_semantics_tests.cpp` (Correção #17)
  - `ps2xRuntime/src/lib/Kernel/Stubs/Pad.cpp` e `ps2xTest/src/pad_input_tests.cpp` (Correção #18)
  - `ps2xRuntime/src/lib/Kernel/Stubs/CD.cpp` (`sceCdCallback` + disparo de `SCECdFuncRead=1`)
  - `ps2xRuntime/src/lib/Kernel/EeScheduler.cpp` (`ctx->cop0_count = static_cast<uint32_t>(m_eeCycle)`)
  - `ps2xRuntime/src/lib/Kernel/Stubs/MPEG.cpp` (Correções #9 e #24)
  - `ps2xRuntime/src/lib/Kernel/Stubs/IPU.cpp` (matriz padrão MPEG-2 em `sceIpuInit`)
  - `ps2xRuntime/src/lib/Kernel/Stubs/GS.cpp` (buffer host em `sceGsExecLoadImage`)
  - `ps2xRuntime/src/lib/Kernel/Stubs/Pad.cpp` (`findGamepadByIndex`, porta/slot no fallback)
  - `ps2xRuntime/src/lib/ps2_pad.cpp` (`PSPadBackend::readState` respeitando `port` e `slot`)
  - `ps2xRuntime/src/lib/gs/gs_cpu_backend.cpp` (`lineDoubleFrame` + `PS2X_DUMP_FRAME`)
  - `ps2xRuntime/src/lib/ps2_memory.cpp` (`D_CTRL (0x1000E000) = 1` + logs de bloqueio DMA)
- **Overrides temporários em `recomp/rumble_overrides.cpp`:**
  - Os 4 desvios do `AUDIO.IRX` foram removidos (Correção #19).
  - `0x001B9420` (`stubSkipFmv`): só existe se o runtime for compilado sem FFmpeg.
- **O que FALTA fazer (backlog):**
  1. **Física:** tração corrigida (Correção #17). Ainda verificar os carros sobrepostos na largada (`Tiberius`): pode ter a mesma causa, mas essa pista não foi testada. Falta também uma corrida completa e outras pistas.
  2. **[PRÓXIMA ETAPA — ver `docs/PROXIMO_SOM.md`] Desempenho 3D:** medido agora em corrida real com `piloto.py` (ver o documento). Há um travamento em aberto (Correção #22).
  3. **Áudio (`AUDIO.IRX`): funcionando (Correção #19).** Falta o reverb do SPU2.
  4. ~~Vídeos (`.FLM`)~~: feitos na Correção #24.
  5. **UI / corte menor:** checar corte à esquerda no rodapé `"enu"` na seleção de veículos 2P (`2026-12-21_21-18-35.png`).
  6. **Limpeza/repositório:** Ghidra CSV para cortar `sub_001D7BB0` em `0x1D7BB8` e remover logs temporários `recomp/test_*.log` / `recomp/*.log`.

## Etapa 0 — Congelar a decomp e preparar o repositório [CONCLUÍDA]
- **O que foi feito:**
  - `PLANO.txt` movido para `docs/plano_decomp_antigo.md` e marcado como **PAUSADA** (a decomp matching permanece congelada como referência).
  - `PS2Recomp` clonado recursivamente em `PS2Recomp/` (commit `5f8756a`).
  - `ps2_recomp.exe` e `ps2_analyzer.exe` configurados e compilados em modo `Release` (`-DPS2X_BUILD_RUNTIME=OFF -DPS2X_BUILD_TEST=OFF -DPS2X_BUILD_STUDIO=OFF -DPS2X_ENABLE_LTO=OFF -DFETCHCONTENT_UPDATES_DISCONNECTED=ON -DCMAKE_EXE_LINKER_FLAGS_INIT=-static`).
  - `ps2_recomp.exe` executado com sucesso (exibe uso/ajuda).
- **Observações / pendências:**
  - `ps2xRuntime`, `ps2xTest` e `ps2xStudio` ainda não foram compilados no Windows com Clang/MinGW (a testar na etapa 2, junto com raylib/FFmpeg/imgui).
  - `PS2Recomp/` ainda não foi adicionado como submódulo git nem listado no `.gitignore` (decidir ao commitar).
  - `Rumble Racing (USA).cue` continua untracked (`.gitignore` ignora `*.bin`, `*.iso`, `*.elf`, mas não `*.cue`).

## Etapa 1 — Extrair e analisar o ELF [CONCLUÍDA — aguardando revisão antes da etapa 2]
- **O que foi feito:**
  - `disc/SLUS_201.74` extraído de `Rumble Racing (USA).bin` via `tools/extract_disc.py`:
    - 71 arquivos no disco
    - ELF SHA-1: `877be26612f103fb7b9a42ec9329753c3f23921b` (979.560 bytes)
    - ROM SHA-1: `2f9c232f9825155dc68fc39323a8c51ae43ef7dc` (`vaddr 0x100000`, `filesz 0xeef80`, `memsz 0x14b000`)
  - Executado `PS2Recomp\build\ps2xAnalyzer\ps2_analyzer.exe disc\SLUS_201.74 recomp\rumble_analyzer.toml`.
- **O que o analisador encontrou:**
  - **2.027 funções** extraídas pela heurística + **117 adicionadas** pela base SCE SDK (0 símbolos, 9 seções, 0 relocações).
  - **423 matches do SCE SDK** (306 renomeadas + 117 adicionadas), confirmando o fim do runtime/SDK exatamente antes de `0x1201F0` (`fptosi@0x00120018`, `fptoui@0x001200A8`, `__negsf2@0x00120140`, `__make_fp@0x00120178`, `fptodp@0x001201A8`).
  - Entry point: `0x100008` (`sub_00100008`), chamando `sub_00109620` (`0x100084`) e `sub_00121620` (`0x10009c`).
  - **214** funções em `stubs` (GS, MPEG, IPU, Kernel, Deci2, Tty, SIF/RPC, FS, Pad, Cdvd, Mc, libc/libm).
  - **208** funções em `entry_points` (funções de biblioteca detectadas sem handler no runtime).
  - **233** entradas em `[mmio]`.
  - **38** patches em `[patches].instructions` — **todos** em `0x105690–0x111ED8` (SDK MPEG/IPU/CDVD, nenhum no código do jogo `0x1201F0–0x1D8000`). **Precisam de revisão antes de recompilar** (são heurísticas `value = "0x0"` / NOP; várias funções `sceCd*` já estão em `stubs`).
  - **0 jump tables detectadas** (risco conhecido: tabelas de switch em `.rodata` como `0x1E8660` não foram encontradas pelo analisador heurístico).
  - Avisos de `Unknown MMI function` (**90** ocorrências) e `self-modifying code` (**107** mensagens, majoritariamente MPEG/IPU do SDK).
  - Funções suspeitas acima de `0x1D8000` (área de dados/microcódigo): `sub_001E5AB0`, `sub_001E6868`, `sub_001E6910`, `sub_001E6940`, `sub_001E7078`, `sub_001E85A0`.
## Etapa 2 — Recompilar o ELF inteiro [CONCLUÍDA]
- **O que foi feito:**
  - Criado `recomp/rumble.toml` a partir de `recomp/rumble_analyzer.toml`, comentando os 38 patches heurísticos de NOP (`0x105690–0x111ED8`) no SDK MPEG/IPU/CDVD.
  - Executado `ps2_recomp.exe recomp\rumble.toml`:
    - **2.085 arquivos** gerados em `recomp/output/`
    - **2.082 funções processadas** (**1.883 recompiladas**, **199 stubs**, **0 skipped**, **0 decode failures**)
    - **57.863 entrypoints adicionais** (incluindo fallback automático para 170 funções com `JR/JALR` indiretos)
    - **0 instruções não suportadas em todo o código real (`0x100008–0x1D7BA0`)**: os 2.430 erros de `unhandled-instruction` ocorreram apenas nas 7 pseudo-funções a partir de `0x1D7BB0` (onde começam microcódigo VU e `.rodata`/strings/floats). Nenhuma delas é chamada diretamente por código recompilado (`0 refs`).
  - `ps2_runtime` e `raylib 5.5` compilados no Windows com Anvil (Clang 23.1.6, `-DPS2X_ENABLE_FFMPEG=OFF -DPS2X_ENABLE_DEBUG_UI=OFF -DPS2X_ENABLE_LTO=OFF`).
  - Criado `recomp/CMakeLists.txt` (sem modificar `PS2Recomp/`) com *unity build* (lotes de 32), `-O1`, e as funções gigantes acima de `0x1D7BB0` isoladas em `-O0`.
  - **`recomp\build\rumble_recomp.exe` compilou e linkou com 0 erros e 0 avisos na primeira tentativa (2m33s).**
- **Smoke test (12 segundos):**
  - Comando: `recomp\build\rumble_recomp.exe disc\SLUS_201.74`
  - Resultado: **rodando sem crash** até o limite de 12s (encerrado manualmente para inspeção).
  - Inicializou janela Raylib **640×448 OpenGL 3.3** (`AMD Embedded Radeon E9170 Series`) e áudio **WASAPI 48 kHz**.
  - Carregou `SLUS_201.74` (`0x100000–0x24b010`, entry `0x100008`).
  - Executou código real do jogo: `SetupHeap`, `SifInitRpc`, e carregou **6 módulos IOP `.IRX` reais do disco** via `ps2xIOP`:
    1. `cdrom0:\MODULES\SIO2MAN.IRX` (`exports=sio2man`)
    2. `cdrom0:\MODULES\MCMAN.IRX` (`exports=mcman`)
    3. `cdrom0:\MODULES\MCSERV.IRX` (`exports=mcserv`)
    4. `cdrom0:\MODULES\PADMAN.IRX` (`exports=padman`)
    5. `cdrom0:\MODULES\LIBSD.IRX` (`exports=libsd`)
    6. `id=6` (`entry=0x531f0 base=0x4a500` — sem nome no stderr; stdout bufferizado não foi descarregado antes do kill; provável `AUDIO.IRX`, mas ainda não confirmado).
  - Único aviso de IOP registrado: `[ps2xIOP] [IOP printf] yet sif hasn't been init`.
  - Logs salvos em `recomp/boot_stdout.log` e `recomp/boot_stderr.log`.
- **Observações / pendências:**
  - `sub_001D7BB0` é um thunk real de 2 instruções (`j 0x1d7b50; nop`), mas a heurística o estendeu até `0x1E5AB0` (3,7 MB de C++). Resolver com CSV do Ghidra (ou CSV mínimo de fronteiras) para acelerar builds e eliminar os 2.430 avisos de `unhandled-instruction`.
  - `recomp/build/`, `recomp/output/` e `recomp/boot_*.log` não devem entrar no git (adicionar ao `.gitignore` se for commitar).
## Etapa 3 — Fazer o jogo avançar sem tela (e já renderizando GS básico!) [CONCLUÍDA — com bypass temporário de áudio]
- **Diagnóstico do primeiro travamento (via LLDB ao vivo):**
  - Após carregar `AUDIO.IRX` (`id=6`), o jogo chamava `sub_001AB4A0` → `sub_001B6100(0x2800, 0x1BBD80)`.
  - `sub_001B6100` registra handler de comando SIF (`sceSifAddCmdHandler(0, 0x1BBD80, 0)`), envia o comando `0x80000001` via `sceSifSendCmd` (`sub_001A79B0`), e entra em loop infinito esperando `sub_0010B630(0x1F) != 0` (que é o `sceSifGetSreg` do guest, lendo `rdram[0x1F7640 + reg*4]`, não identificado pelo analisador).
  - Causa raiz no `PS2Recomp`: `ps2_stubs::sceSifSendCmd` (`PS2Recomp/ps2xRuntime/src/lib/Kernel/Stubs/SIF.cpp`) só trata DMA `src/dst/size` e ignora `a0/a1/a2` (não encaminha comandos SIF EE→IOP para o `ps2xIOP`), e `IopRpcBridge::dispatchSifCmdImport` caso `10` (`sceSifAddCmdHandler` no IOP) é no-op.
- **O que foi feito:**
  - Criado `recomp/rumble_overrides.cpp` usando `PS2_REGISTER_GAME_OVERRIDE` (sem editar `PS2Recomp/`):
    - Desliga buffering de `stdout`/`stderr` para logs imediatos.
    - Aplica bypass temporário em `0x001B6100` retornando `-1` (o próprio jogo trata isso em `sub_001AB4A0` e pula a inicialização do áudio).
  - Extraídos **todos os 71 arquivos do disco (499,0 MB)** de `Rumble Racing (USA).bin` para `disc/` (fora do git).
- **Resultado do teste (15s):**
  - **Zero crashes, zero erros em stderr, zero arquivos faltando.**
  - O jogo carregou e executou normalmente:
    - `PS2 GsSetCrt: interlaced=1, videoMode=2, frameMode=1`
    - `[sceCdSearchFile:ok] path="\\DATA\OPENING\MC_STATE.LSC;1" lsn=0x100000 size=0x14222 sectors=0x29`
    - Upload de pacote GIF de **1.003.584 bytes** (`[gs:gif] idx=2`) + dezenas de primitives/sprites (`[gs:kick]`, `[gs:texa]`)
    - Double-buffering ativo (`displayFbp=0` / `displayFbp=56`, `512×448`) com **819 frames enviados em 15s (~55 FPS)** (`tick=840`, `dma=836`, `gif=5`, `activeThreads=1`)
    - Polling contínuo do Memory Card (`[MC] GetInfo port=0/1`, `[MC] GetDir port=0 '/BASLUS-20174RUMRA...'`, `[MC] Sync cmd=13 result=-4`)
    - Execução ativa de microcódigo VU1 (`VU1Interpreter::calculatePairReadyCycle` visto via LLDB no run2)
  - Logs salvos em `recomp/run2_out.log`, `recomp/run2_err.log`, `recomp/run3_out.log` e `recomp/run3_err.log`.
## Etapa 4 (início) — Correções gráficas encontradas no primeiro teste com imagem
- **Sintomas no print inicial (`2026-12-21_20-12-07.png`):**
  1. Metade inferior (`y = 224..447`) coberta por um retângulo branco sólido.
  2. Metade superior quase escura e (após corrigir a altura) imagem `MC_STATE.LSC` com ruído colorido em blocos `8×8`/`16×16`.
- **Causa raiz #1 — Faixa branca inferior (`PS2Recomp/ps2xRuntime/src/lib/gs/gs_cpu_backend.cpp`):**
  - `sub_00122690` chama `sceGsResetGraph(0, 1 /*INTERLACE*/, 2 /*NTSC*/, 1 /*FRAME*/)` e `sceGsSetDefDBuffDc(..., PSMCT24, 512, 224, 2, PSMZ24, 0)`.
  - `libgraphDefDispEnv` (`GS.cpp:83`) define `DISPLAY.DH = 447` (`2 * 224 - 1`) com `MAGV = 0`, enquanto os framebuffers têm altura `224` (`fbp0=0`, `fbp1=56`, `zbp=112`).
  - `GSCpuBackend::PresentFromLocalMemory` ignorava `SMODE2` e lia **448 linhas**, vazando para o Z-buffer branco em `fbp=112`.
  - **Patch:** em modo `SMODE2 INT=1, FFMD=1` (`FRAME`) com `MAGV=0`, lê `(DH + 1) / 2` linhas (224) e faz *line-double* para 448 linhas na apresentação. Também adicionado dump diagnóstico opcional via `PS2X_DUMP_FRAME`.
- **Causa raiz #2 — Blocos `8×8`/`16×16` corrompidos (`PS2Recomp/ps2xRuntime/src/lib/Kernel/Stubs/IPU.cpp`):**
  - `ps2_stubs::sceIpuInit` tinha **endereços hardcoded de outro jogo**: `IQVAL_BASE=0x1721e0`, `VQVAL_BASE=0x172230` e `SETD4_CHCR_ENTRY=0x126428`.
  - No Rumble Racing isso carregava **instruções R5900 aleatórias** como matriz de quantização MPEG-2 (`SETIQ intra[0..15]: 244 0 2 99 197 160 42 212...`).
  - O `sceIpuInit` real do Rumble Racing (`0x108CD8`) usa a tabela em `0x1DBEE0`, que é a matriz padrão MPEG-2 (`8, 16, 16, 19, ... 69, 69, 83`).
  - **Patch:** removidos os endereços hardcoded de outro jogo em `ps2_stubs::sceIpuInit` e substituídos pela matriz padrão MPEG-2 (intra zigzag + non-intra `16`).
- **Resultado verificado (`recomp/frame_fixed.png`, `tick=180`, `512×448`):**
  - Faixa branca eliminada, brilho normal e arte de fundo `MC_STATE.LSC` **nítida e limpa** (carros amarelo/vermelho/roxo, céu azul e caixa translúcida arredondada perfeitos).
- **Correção #3 — Tela preta após Memory Card (`[guest-branch:missing-target] pc=0x1c15b0 ra=0x1bf65c`):**
  - No print `2026-12-21_20-22-23.png`, ao avançar do Memory Card, o jogo caiu em `missing-target` chamando `0x001C15B0` via `jalr` (vtable em `0x001ED91C`).
  - A decompilação congelada (`src/tu_001C1560.c`) confirmou que `0x001C15B0` é um método real.
  - Uma varredura no ELF encontrou **15 métodos de vtable faltando** (`0x001C07A0` a `0x001C25A0`), que o `ps2_analyzer` havia engolido dentro de funções vizinhas.
  - Adicionados os 15 em `entry_points` no `recomp/rumble.toml` e recompilado (`57.878` entrypoints, todos registrados em `register_functions.cpp`).
- **Correção #4 — Fontes faltando na tela de Memory Card (`PS2Recomp/ps2xRuntime/src/lib/Kernel/Stubs/GS.cpp`):**
  - O jogo carrega o atlas de fonte `256×106` em formato **`P4HL` (`0x24`)** nos 4 bits altos da VRAM do Z-buffer (`zbp=112`, `tbp0=3584`) via `sub_001CFFF0` → `sub_0012B140` → `sub_00128800` → `sceGsExecLoadImage`.
  - O stub `ps2_stubs::sceGsExecLoadImage` alocava o pacote GIF temporário com `runtime->guestMalloc`, que falhou para o upload de `13.664` bytes (`[execLoad] guestMalloc FAILED bytes=13664 (qwc=854)`), deixando `tbp0=3584` completamente zerado (`nz=0`). As 3 CLUTs de `128` bytes (`5376..5378`) haviam passado.
  - **Patch:** `sceGsExecLoadImage` agora monta o pacote em um `std::vector<uint8_t>` no host e envia diretamente via `runtime->memory().processGIFPacket(...)`, sem depender do heap do guest.
  - **Verificado visualmente (`recomp/frame_font.png`, `512×448`):** texto `"Checking for Memory Card (PS2)..."` nítido, dourado e com sombra sobre a caixa translúcida (`nz=12730`).
- **Correção #5 — Travamento na tela preta após Memory Card (`pc=0x1c0738 ra=0x1c0660`, `dma=405 gif=8`):**
  - Com os 15 métodos de vtable corrigidos, o `missing-target` em `0x1c15b0` sumiu, mas o jogo passou a travar em `sub_001C0530` (`0x1c0738–0x1c074c`) esperando `D_STAT (0x1000E010) & 0x100` (`CIS8`, DMA `fromSPR`).
  - **Causa raiz #5a (`PS2Recomp/ps2xRuntime/src/lib/ps2_memory.cpp`):** `PS2Memory::initialize` deixava `m_ioRegisters` vazio sem `D_CTRL (0x1000E000)`. Quando o jogo fazia read-modify-write em byte (`Load8(0x1000E000)` → limpa bit 1 `RELE` → `Store8(0x1000E000)`), lia `0` e gravava `0`, zerando `DMAE` (bit 0) e **desabilitando todo o DMAC permanentemente**. Inicializado `m_ioRegisters[0x1000E000u] = 1u;` no `initialize()`.
  - **Causa raiz #5b (`recomp/rumble.toml` `[mmio]`):** Uma varredura em `recomp/output/*.cpp` encontrou **9 acessos MMIO não marcados** pelo `ps2_analyzer` (gerados como `READ8`/`WRITE8`/`WRITE32` crus em `rdram`):
    - `0x10985c` = `0x1000f000` (`I_STAT`), `0x1a8300` = `0x1000b400` (`D4_CHCR`), `0x1a8348` = `0x1000b000` (`D3_CHCR`),
    - `0x1c0684`/`0x1c0a10`/`0x1c1198`/`0x1c17b0` = `0x1000d080` (`D8_SADR`),
    - `0x1c068c`/`0x1c06a4` = `0x1000e000` (`D_CTRL`).
    - Adicionados ao `[mmio]` do `recomp/rumble.toml`, `recomp/output/` regenerado e `rumble_recomp.exe` recompilado.
  - Traces temporários `[font]`/`[gstx]` removidos de `gs_cpu_backend.cpp` (mantidos `PS2X_DUMP_FRAME` opcional e logs de bloqueio `[dma]`/`[sprdma]` em `ps2_memory.cpp`).
- **Correção #6 — Novo travamento após `FE2.TRK;1` (`pc=0x1ab880 ra=0x1acc10`, `dma=373 gif=2`):**
  - Após a Correção #5, o jogo **passou** de `sub_001C0530` e da tela de Memory Card, procurou e encontrou `\\DATA\FEND\FE2.TRK;1` (`lsn=0x10002a size=0x239a000`), e avançou até `sub_001ACC00` → `sub_001AB860`.
  - **Causa raiz:** `sub_001AB860` espera `gp+0x1AEC != 0` (resposta do callback SIF de `AUDIO.IRX`, `sub_001ABD80`), após `sub_001ABA00` enviar comandos via `sub_001B6290`. Como `sub_001B6100` estava contornado sem encaminhamento SIF EE↔IOP, a resposta nunca chegava.
  - **Correção temporária (`recomp/rumble_overrides.cpp`):** adicionados overrides temporários em `0x001AB860` (retorna `1`), `0x001ABA00` (no-op) e `0x001B6290` (no-op) até a implementação da ponte SIF bidirecional para `AUDIO.IRX`.
- **Correção #7 — Travamento lendo `EAGAMES.FLM;1` (`pc=0x1b7bd0`, `PS2Recomp/ps2xRuntime/src/lib/Kernel/Stubs/CD.cpp`):**
  - Após o Memory Card, o jogo abria `\DATA\OPENING\EAGAMES.FLM;1` e travava em `sub_001B7BA0` (`0x1b7bd0`) esperando os 64 chunks `MPG2` no pool de stream.
  - **Causa raiz:** `sub_001224D0` registra `sceCdCallback(0x1220E0)`, mas `sceCdCallback` era um stub vazio retornando `0`. Assim, `sub_001220E0(1)` (`SCECdFuncRead`) nunca disparava, mantendo `-0x274C($gp)=1` e impedindo `sub_001242A0` de ler os chunks.
  - **Patch:** implementado `g_cdCallbackFunc` em `CD.cpp` (salvo/retornado por `sceCdCallback` e zerado em `sceCdInit`). Em `sceCdRead`, quando `ok == true`, enfileira `GuestInvocationKind::RpcCallback` com `$a0=1` (`SCECdFuncRead`), preservando `$gp`.
  - **Verificado:** o jogo passou de `0x1b7bd0` para `sub_001B9090` (`0x1b90e4..0x1b90f4`).
- **Correção #8 — Timer de frame travado em zero (`pc=0x1b90f4`, `PS2Recomp/ps2xRuntime/src/lib/Kernel/EeScheduler.cpp`):**
  - `sub_001B88E0` controla o avanço de frames de vídeo via `sub_00163E60` → `sub_00163DD0` (`mfc0 $a0, Count`), multiplicando o delta por `1/294912000.0`. Como `ctx->cop0_count` nunca era atualizado no runtime, o timer ficava preso em `0`.
  - **Patch:** em `EeScheduler::advanceGuestCycles`, atualizado `ctx->cop0_count = static_cast<uint32_t>(m_eeCycle);`.
  - **Verificado:** o jogo passou de `0x1b90f4` e entrou em `sceMpegGetPicture`.
- **Correção #9 — Deadlock em `sceMpegGetPicture` sem FFmpeg (`pc=0x1b8a14`, `PS2Recomp/ps2xRuntime/src/lib/Kernel/Stubs/MPEG.cpp`):**
  - Como o build está com `PS2X_ENABLE_FFMPEG=OFF` (`PS2X_HAS_FFMPEG=0`), `sceMpegGetPicture` caía em `waitExternal(...)` esperando frames (`[MPEG:GetPicture] waiting for frames, mpeg=0xd94850 ended=0 failed=0 sawInput=0`) e nada jamais acordava a thread.
  - **Patch:** em `sceMpegGetPicture`, sob `#if !PS2X_HAS_FFMPEG`, quando `playback.decodedFrames.empty()`, registra um aviso único, marca `decoderFailed`/`streamEnded = true`, grava `1u` em `inner + 0x00` (para que `sub_001075A8` / `sceMpegIsEnd` sinalize EOF e `sub_001B88E0` + `sub_001B9090` encerrem o vídeo via `sub_001B8790`), escreve frame em branco se `frameCount == 0` e retorna `-1`.
  - **Verificado (`2026-12-21_21-12-31.png`):** o jogo saiu de `EAGAMES.FLM;1`, carregou `SPLASH1.LSC;1` e exibiu a tela de carregamento `FE.LSC;1` (logo Rumble Racing, fundo e barra dourada nítidos, sem quadro branco).
- **Correção #10 — Barra de carregamento travada em 0% (`recomp/rumble_overrides.cpp`):**
  - Na tela de carregamento (`FE.LSC;1`), o jogo girava em `sub_00165B50` com `st=1`, `idx=1`, `cnt=2`, `b48=0xBACAC0`, `hnd=1 (EAGAMES.FLM;1)`, `pos=0x294000`, `eof=1`, sem nunca ler `FE2.TRK;1` (`idx=0`).
  - **Causa raiz:** ao abrir `EAGAMES.FLM;1` por cima de `FE2.TRK;1` (`sub_001B9420` → `sub_00125F30`), o parser `sub_001242A0` enfileirava chunks de áudio **`VAGM`** (incrementando o refcount dos buffers de CD em `gp[-0x1B48]`). Com `AUDIO.IRX` contornado, esses buffers nunca eram liberados, fazendo `sub_00125E30(1)` retornar `-1` e deixar `stIdx=1` preso no FMV já esgotado (e a 2ª chamada a `sub_00125F30` falhar com `-102`).
  - **Correção temporária (`recomp/rumble_overrides.cpp`):** sob `#if !PS2X_HAS_FFMPEG`, override em `sub_001B9420` (reprodução de `.FLM`, retorno `void`) para pular o FMV antes de abrir o stream, até que FFmpeg e a ponte SIF de `AUDIO.IRX` sejam habilitados.
  - **Verificado (`2026-12-21_21-18-16.png` e `2026-12-21_21-18-35.png`):** `EAGAMES.FLM` e `INTRO.FLM` foram pulados, `FE2.TRK;1` carregou (`st=4`, `b44=0`, `b48=0`), e o jogo chegou ao **Menu Principal** e à **seleção de veículos 3D (2 Players — Silver Streak)**!
- **Correção #11 — Porta 2 espelhando Porta 1 no menu (`PS2Recomp/ps2xRuntime/src/lib/Kernel/Stubs/Pad.cpp` e `src/lib/ps2_pad.cpp`):**
  - Ao apertar X no menu 1 Player, o jogo mostrava `"Controller in controller port 1 needs to be used for 1 Player."`.
  - Primeiro ajustado o fallback em `Pad.cpp` (`findGamepadByIndex`), mas o log ainda mostrava `port=1 guestButtons=0x0040` porque `PSPadBackend::readState` em `ps2_pad.cpp` **ignorava `port` e `slot`** (`int /*port*/, int /*slot*/`), retornando o mesmo gamepad/teclado para ambas as portas.
  - **Patch completo:** `PSPadBackend::readState` agora retorna neutro fora de `slot == 0` / `port in {0, 1}`, mapeia o gamepad `port` para cada porta e restringe o teclado somente à porta `0`.
- **Correção #12 — Desempenho / logs agressivos (`recomp/CMakeLists.txt`, `recomp/rumble_overrides.cpp` e `PS2Recomp/build`):**
  - Desativados `PS2_FUNCTION_LOG_TRACKER=1`, `AGRESSIVE_LOGS=1`, `PS2X_ENABLE_IOP_RPC_TRACE=1` e `PS2_RUNTIME_LOGS=1` em `recomp/CMakeLists.txt` e removidos os hooks temporários de diagnóstico + `_IONBF` de `recomp/rumble_overrides.cpp`.
  - Porém `PS2Recomp/build/CMakeCache.txt` ainda estava com `PS2X_ENABLE_RUNTIME_LOGS=ON` e `PS2X_ENABLE_AGRESSIVE_LOGS=ON`, então `libps2_runtime.a` continuava imprimindo `[gs:copy-prim]`, `[frame:upload]` e `[padread]`. Reconfigurado e recompilado `ps2_runtime` com ambos `OFF`.
  - **Diagnóstico `PS2X_GS_STATS=1` na seleção de veículos 2P:** `idle=6.1%`, `capture=7` (~7 FPS), `prims/s=~156k`, `textureFlush=3782/s`, `serialBatch=3752/s`, `submitOther=18.9%` — ou seja, além dos logs, o rasterizador CPU também sofre com muitos `TEXFLUSH` em série (`prims/batch=2.5`) em cenas 3D.
- **Marco alcançado — Pista 3D carregada (`2026-12-21_21-29-47.png`):**
  - Após a Correção #11 (`ps2_pad.cpp`) e a Correção #12 (`PS2Recomp/build` sem logs agressivos), o modo **1 Player** funcionou e carregou a **corrida 3D completa** (céu, sol, pista, árvores, cerca, grama, sombras, os 8 carros incluindo `Silver Streak` / `PLAYER 1`, minimapa, `Lap: 00:00.00`, `8/8`, `1/3`, `000 MPH`, `-00.7 Purple Haze`, contagem `3`).
  - **Diagnóstico `PS2X_GS_STATS=1` na corrida:** a thread GS ficou **69,5% ociosa** (`idle=69.5%`, `submitOther=11.0%`, `serialBatch=7.3%`, `untracked=6.6%`, `alone=4.3%`, `capture=0.1%`), porém o jogo continuou enviando `72k–84k tristrips/s` e alternando `fbp=0`/`fbp=56` (`idle=1600/s`) — ou seja, **não travou**, o gargalo está na **thread EE**.
  - **2ª pista testada (`2026-12-21_21-35-25.png`):** o carro **está correndo** (`GO!!!`, `Lap: 00:00.67`, `012 MPH`, `-02.0 Purple Haze`, túnel/prédios/céu/HUD perfeitos)!
  - **Causa raiz medida (`[vustats]`):** `calls/s=6062–6508`, `pairs/s=2.48M`, `cycles/s=3.51M`, `budgetHits=0`, **`vu1Busy=94.9%`** (~380 ns por par de instruções VU1!).
- **Correção #13 — Otimizações zero-risco no `VU1Interpreter` (`PS2Recomp/ps2xRuntime/include/runtime/ps2_vu1.h` e `src/lib/vu/ps2_vu1_core.cpp`):**
  1. `resetScheduler()` fazia `m_xgkick = {};`, zerando um buffer de **64 KB** a cada `MSCAL` (`6.500`/s ≈ **426 MB/s de `memset` desperdiçado**). Agora reseta apenas os campos de controle.
  2. `getDecodedInstructionPairForPc()` agora retorna `const DecodedInstructionPair &` (evita cópia por valor 2,48M vezes/s).
  3. Contadores ativos (`m_flagCount`, `m_efuCount`, `m_storeCount`, `m_vfCount`, `m_viCount`, `m_accCount`) adicionados para `commitReadyPipelines()` dar early-out em O(1) e parar os loops assim que `remaining == 0`, limpando só `valid = false`; `pipelinesPending()` virou O(1).
  4. Removida a chamada redundante a `commitReadyPipelines()` dentro do loop (chamada 1× antes do loop, já que `advanceOneCycle()` chama ao fim de cada ciclo).
  - **Resultado medido na 3ª pista (`-02.2 Tiberius`, `2026-12-21_21-42-57.png`):**
    - Vazão do VU1 subiu **+36%**: `2.48M` → **`3.38M pairs/s`** (`~284 ns/par`), `103k–111k tristrips/s`, `vu1Busy=95.6%`, `vsync` em ~**3,2 FPS** (`16` vsyncs/5s).
    - `Tiberius` pareceu mais pesado que `Purple Haze` por ter muito mais geometria; o `gsstats` mostrou `gs-thread` em **37,7% ocupada** a 3,2 FPS (`idle=62.3%`, `submitOther=15.5%`, `serialBatch=9.7%`, `untracked=6.6%`, `alone=4.1%`) — o que coloca o **teto do rasterizador CPU** atual em torno de **~8–9 FPS** nessa pista.
    - Carros vermelho/roxo sobrepostos na largada (print durante a contagem `1`, `-02.2 Tiberius`, `Lap: 00:00.00`) — provável física/AI da largada ou delta de frame lento (nossas otimizações no VU1 preservaram a semântica exata).
- **Correção #14 — Reescrita do núcleo do interpretador VU1 (`ps2_vu1.h`, `src/lib/vu/*`):**
  - Escritas em VF/VI/ACC são imediatas (as leituras já têm interlock); só MAC/status/clip, Q, P e XGKICK continuam atrasados. Handlers escolhidos na decodificação, FMAC em SSE4.1 com flags calculadas em `double` (o `long double` ficou só para os casos-limite), XGKICK copiado em bloco, cache de decodificação validado pelas próprias palavras da instrução.
  - **Verificado:** 6.000 chamadas reais gravadas na corrida com resultado idêntico bit a bit ao interpretador anterior (registradores, flags, ciclos, memória do VU e pacotes GIF); 41/41 testes de VU1 do PS2Recomp.
- **Correção #15 — Rasterizador GS em SSE4.1 e fila por pacotes (`gs/*`):**
  - Laços SIMD para triângulos/sprites CT32/CT24 com Z32/Z24, comandos enviados em pacotes de 64 e sprites que leem o próprio framebuffer desenhados em paralelo. Em replay de direção: `134` → `~24 ms/quadro`.
  - **Verificado:** VRAM e quadros idênticos em 5 capturas da primeira corrida. Outras pistas e corridas completas ainda não foram comparadas.
  - O teste `CT32 raster writes alias cleanly...` do PS2Recomp passou a falhar porque lê a VRAM sem sincronizar; com 1 thread ou `TEXFLUSH` antes da leitura ele passa. Outras 3 falhas (`sceGsExecLoadImage`) já existiam, por causa da Correção #4.
- **Correção #16 — Recompilação estática do microcódigo VU1 (`tools/vu1_recompile.py`, `recomp/CMakeLists.txt`, `ps2_vu1_recompiled.{h,cpp}`):**
  - O gerador lê os 2 microprogramas do ELF (uploads VIF `MPG`; 354 e 1.440 pares) e emite C++ na pasta `recomp/build/` durante o build. Cada bloco é especializado pelo estado do pipeline, então esperas, atraso das flags e latência de Q/P são resolvidos na geração.
  - O runtime usa o código gerado só quando a memória do VU1 contém exatamente aquele programa e o PC é uma entrada conhecida; o resto continua no interpretador (`interpreted=` no `[vustats]` conta esses casos). `PS2X_VU1_INTERPRETER=1` força o interpretador.
  - Limitação: `status` e o `MAC` final não são mantidos, porque nenhum dos 2 programas os lê.
  - **Verificado:** 6.000 chamadas gravadas idênticas ao interpretador original (registradores, clip, ciclos, memória e pacotes GIF), de ~32 para ~1,3–3 ns por ciclo. No teste diferencial com dados aleatórios (inclusive Inf/NaN/denormais) a única divergência é a regra do `MADD`/`MSUB`: o código novo usa o produto já truncado para float e com denormal zerado; o interpretador decide underflow/overflow com o produto exato. Com essa regra igualada, zero diferenças. Com dados reais ela não apareceu.
- **Correção #17 — Carro sem tração: `CVT.W.S` arredondava em vez de truncar (`ps2_runtime_macros.h`):**
  - A FPU do EE só arredonda em direção a zero, e o compilador do jogo usa `cvt.w.s` para todo `(int)` em C. O macro usava `nearbyintf`.
  - Em `0x00162670` (altura do chão), as conversões em `0x162774` (x) e `0x162788` (z) escolhiam a célula errada da grade em cerca de metade das consultas, e o jogo recebia "sem chão". Isolado por ponto de chamada: só essas duas já causam o bug, e sem elas ele some.
  - Também corrige o `dt` da física em `0x164D48` (0,0175 → 0,016667; o jogo andava ~5% rápido).
  - **Verificado no jogo (`True Grits`):** de `002 MPH` aos 14 s para `119 MPH`; os rivais largam e avançam normalmente no minimapa. Por mudar um macro, exige recompilar todo o `recomp/output`.
- **Correção #18 — Analógicos sem função (`Stubs/Pad.cpp`):**
  - O jogo (`0x00122A00`) procura o modo 7 (DualShock) na tabela de `scePadInfoMode` para ligar os analógicos. O runtime listava só o modo atual (4, digital), e o jogo tratava o controle como digital. Agora a tabela é fixa, `{4, 7}`.
  - **Verificado no jogo:** analógico esquerdo vira o carro (na versão anterior era ignorado), direito acelera/dá ré, `○` freia, `Select` segurado reposiciona. Mapa completo em `Game Options → Controller Config`.
  - Ainda sem efeito: vibração (`scePadSetActDirect` só responde sucesso).
- **Correção #19 — Som: `AUDIO.IRX` real, sem desvios:**
  - **Ponte SIF:** `sceSifSendCmd` lia destino e tamanho na pilha (no EE são `t0`/`t1`) e não chegava ao IOP. Agora os comandos passam nos dois sentidos, com SREGs, handlers por módulo e o `gp` do callback do jogo (`SIF.cpp`, `iop_rpc.cpp`, `iop_emulator.cpp`).
  - **Vblank do IOP:** `RegisterVblankHandler` só respondia sucesso; o driver usa esse callback como relógio (`iop_vblank.cpp`).
  - **Memória:** o heap parava em `0x1F00000`, o pool principal do jogo ocupava tudo e o buffer de som não cabia, então o jogo mandava o driver encerrar. O limite agora é `0x1FC0000`, e os pools internos do runtime foram para a área do kernel (`0x80000`–`0xB1000`).
  - **Abaixo de 60 vsyncs/s:** o SPU2 produz menos de 48000 amostras/s e havia 2 a 5 cortes de som por segundo. `Spu2TimeStretcher` alonga o som sem mudar o tom: zero cortes medidos entre 40 e 60 vsyncs/s.
  - **Verificado no jogo:** som no menu e na corrida, buzina visível no espectrograma, pausa, saída para o menu e segunda corrida. Ainda não foi ouvido por uma pessoa.
  - `tools/testes_runtime.sh` roda as suítes: IOP 5/5, `ps2x_tests` 545/550 (falhas conhecidas listadas em `docs/PROXIMO_SOM.md`).
- **Correção #20 — Desempenho: thread EE deixa de ser o gargalo:**
  - Motivo: o usuário notou o som desacelerando em partes da pista (abaixo de 60 vsyncs/s o som é alongado).
  - `UNPACK` do VIF1 com caminhos especializados, inclusive com máscara (~16% → ~5% da thread EE), testado contra um modelo de referência.
  - GS: o estado de desenho só é remontado quando um registrador muda, e a trava da fila é tomada uma vez por pacote, não por triângulo (até 2,7 milhões/s).
  - Pacotes GIF e cadeias de DMA sem cópia ou alocação extra; arredondamento do VU1 só pelo MXCSR; registradores do IPU/GIF sem busca em hash a cada ponto de verificação; código do jogo em `-O2`.
  - **Medido na `True Grits` (médias de 5 s):** pior caso de 40–45 para 54–56 vsyncs/s; a maior parte do tempo em 58–60. As cenas não são idênticas entre as medições. Sem cortes de áudio.
- **Correção #21 — Quedas curtas de velocidade (True Grits e Flip Out):**
  - Motivo: o usuário ainda ouvia desacelerações. Médias de 5 s escondiam quedas de 1 a 3 s até 52 vsyncs/s.
  - GS: toda troca de textura sem paleta era tratada como leitura no endereço 0 (o framebuffer) e esvaziava a fila; agora é ignorada. `TEXFLUSH` e cargas de paleta só esvaziam se houver conflito (~980 → ~110 esvaziamentos/s por `TEXFLUSH`).
  - Pacotes GIF decodificados em thread própria (`GIFThread`), em ordem.
  - Som: quedas de ~1 s são absorvidas pela reserva de áudio, com reposição de 2%.
  - Testes novos: paralelo = serial com paletas/`TEXFLUSH` ao acaso; thread de pacotes invisível para o jogo (VRAM, registradores e quadro exibido); queda de 1 s sem esticar o som.
  - **Medido por segundo:** pior caso de 52 para 57,7 na `True Grits`; `Flip Out` em 60, exceto a largada (56,7).
- **Correção #22 — Interrupções do processador de som, vigia de travamento e piloto de teste:**
  - Motivo: o usuário teve um travamento na `Flip Out` logo após um nitro de manobra, com o som preso. **Causa ainda não encontrada**; não foi reproduzido em corrida.
  - Interrupções do IOP (DMA, CDVD, SIF, timer, vblank) não entram mais umas dentro das outras, nem em trechos com `CpuSuspendIntr`. Antes isso ocorria raramente; foi visto em uma corrida com nitro. Teste novo em `iop_emulator_tests.cpp`.
  - Vigia: se o jogo para de desenhar por 4 s, grava `travamento.txt`, `travamento_ram.bin` e `travamento_iop.bin`.
  - `tools/teste_jogo/piloto.py` corre de verdade pela linha da IA. Os números das Correções #20 e #21 vieram de um carro quase parado e não representam uma corrida.
- **Correção #23 — Seções críticas do jogo respeitadas (`EeScheduler.cpp`):**
  - Motivo: procurando a causa do travamento da `Flip Out`. **Continua sem causa provada.**
  - Tratadores (SIF, alarme, vblank, RPC) agora esperam o `ei` quando o jogo está em `di`, e a troca de thread só acontece quando o tratador termina, como no PS2.
  - Dois testes novos, que falham sem a correção. `ps2x_tests`: 551/556 (as mesmas 5 falhas conhecidas).
  - `held_irqs` na linha `[perf]` conta quantos tratadores esperaram; ficou em 0 nas corridas de teste, então o defeito é raro ou não ocorre nelas.
- **Correção #24 — Vídeos `.FLM` com imagem e som (`Stubs/MPEG.cpp`):**
  - FFmpeg ligado (`PS2X_ENABLE_FFMPEG=ON`); o pacote MSVC liga sem mudanças com o nosso Clang. O desvio de `0x1B9420` só existe sem FFmpeg.
  - `sceMpegGetPicture` agora chama a função de "faltam dados" do jogo, em vez de esperar um fluxo de CD que este jogo não usa. `sceMpegAddBs` arredonda o tamanho como a biblioteca original (sem isso, 600 erros de decodificação só na `EAGAMES`; com isso, 0).
  - Os blocos de som `VAGM` funcionam com o driver real; o carregamento não trava mais.
  - **Medido:** os 4 vídeos até o fim, a 2 vsyncs por quadro; som começando a até ~30 ms da imagem e sem se afastar mais que isso em 1min45; cores a até 4/255 do original nas fotos do `PAYOFF`. Pular com X e o menu Showcase funcionam.
  - Corridas depois da mudança (45 s): `True Grits` média 59,8 e pior 55,9; `Flip Out` média 60,0 e pior 59,8.
  - Aviso `[SIF] LOST` no log quando um comando de som é descartado; nenhum apareceu.
  - Pastas de teste agora ficam em `build/`, dentro do projeto. O controle de teste não abre mais `pad.txt` a cada leitura (deixava o jogo a 2 vsyncs/s durante a espera da `INTRO`).
- **Correção #25 — Memória entre pistas e espera da leitura do sol (`gs_cpu_backend.cpp`, `gs_frontend.cpp`, `Stubs/GS.cpp`):**
  - **Memória:** a reserva de pacotes de comando do GS crescia sem limite; agora guarda no máximo 256. Nas 15 pistas: de 214 → 272 MB para 195 → ~220 MB, estável da 6ª em diante.
  - **`Touch and Go`:** a leitura de profundidade do brilho do sol (`0x1BCF10`) parava a EE até o GS terminar o quadro. A espera passou para onde o jogo usa o resultado (`0x1BD2E0`), com os mesmos dados. `sceGsSwapDBuffDc` também não esvazia mais a fila. Pior segundo de 50,9–54,9 para 55,7–57,9.
  - **Power-ups:** as quedas vêm de efeitos transparentes sobrepostos, não de um tipo só. Texturas decodificadas antes do desenho e AVX: 12% e 20% menos tempo nas gravações dos piores momentos, com imagem idêntica.
  - Testes: `ps2x_tests` 553/558 (as mesmas 5 falhas). O teste novo do cache de texturas falha quando a conferência da VRAM ou a da paleta é retirada; o da thread de pacotes agora cobre as leituras adiadas.
  - Ferramentas: `medir.sh lento` com o piloto novo e as esperas de cada thread; `memoria.py`; gravação e replay do GS.
- **Pistas liberadas (22/12/2026):** `tools/teste_jogo/liberar_pistas.py` abre as 15 pistas no save, sem mexer no resto. Corrida curta em todas (`medir.sh pistas`): nenhuma travou; médias de 58,6 a 60,0 vsyncs/s. Formato do save e detalhes em `docs/PROXIMO_SOM.md`, "Pistas".
- **Memory card (sem bug):** `save data was not found` significa cartão presente e vazio. Salvar em `Game Options → Load and Save → Memory Card (PS2) → Save` funciona, e o save é carregado no boot seguinte.
- **Próximos passos:**
  1. Decidir prioridade: (a) otimização curta de VU1/GS CPU (~3 → ~6–9 FPS), (b) backend GPU (OpenGL/Vulkan) + fast-path/JIT de VU1 para 30–60 FPS, (c) investigar física/sobreposição dos carros, (d) ponte SIF de `AUDIO.IRX` (som) ou FFmpeg (vídeos).
  2. **Checar pequeno corte à esquerda** do rodapé na seleção de veículos (`"enu"` em `2026-12-21_21-18-35.png` — conferir `DISPLAY1` / `scissor` / offset X).
  3. ~~Investigar esgotamento do `guestMalloc`~~ (resolvido na Correção #19).
  4. ~~Implementar ponte SIF EE→IOP~~ (feito na Correção #19).
  5. **Ghidra CSV** (`ExportPS2Functions.java`) para corrigir a fronteira de `sub_001D7BB0` (limpar os 2.430 avisos).
  6. ~~FFmpeg / vídeo~~ (feito na Correção #24).
  7. **Salvar patches do `PS2Recomp`** em `patches/` (ou fork) quando for organizar/commitar o repositório.
