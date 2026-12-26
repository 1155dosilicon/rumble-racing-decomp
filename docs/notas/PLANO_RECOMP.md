# Rumble Racing (PS2, SLUS-201.74): plano de recompilação estática

## Objetivo (leia primeiro)

Rodar o jogo **nativamente em x86_64 (Linux, depois Windows)**, usando **recompilação estática**:
traduzir o ELF original do R5900 para C++ e compilar com GCC/Clang.

**NÃO é objetivo** reconstruir o código-fonte original nem fazer match byte a byte com o compilador.
O trabalho de decompilação com match feito até agora (pasta `pilot/`, `tools/build.py`, `progresso/`)
fica **congelado**: não apague, mas não continue. Ele só será usado depois, para substituir
funções específicas quando fizer sentido (depurar, corrigir bug, modificar).

Caminho crítico = **ter o jogo executando o mais cedo possível**, mesmo feio e lento,
e melhorar a partir daí.

## Base técnica

Usar o **PS2Recomp** (https://github.com/ran-j/PS2Recomp) como recompilador e runtime.
Módulos: `ps2xAnalyzer` (gera TOML), `ps2xRecomp` (ELF + TOML -> C++), `ps2xRuntime`
(memória, syscalls, stubs de GS/VU/arquivos) e `ps2xIOP` (serviços do IOP em alto nível).

Antes de qualquer coisa, **leia o README do PS2Recomp** e use os comandos e formatos de TOML
que estão lá. Não invente flags. Se algo no README estiver desatualizado, confira no código.

Referências úteis:
- Ports nativos de God of War feitos com PS2Recomp (KIexster/god-of-war-recomp, Vnnc1/gow-native-pc)
  mostram um pipeline completo: patches do runtime, TOML de configuração, GS nativo, VU1 compilado.
- PCSX2 como referência de comportamento do hardware.

## Regras

- Nenhum byte do jogo (ELF, ISO, dados, assets) entra no git ou em releases.
  O usuário fornece o próprio disco. Ignorar no `.gitignore`.
- **Licença:** PS2Recomp é GPL-3.0. Usá-lo como base torna o projeto GPL-3.0.
  Não copiar código de projetos AGPL. Registrar de onde vem cada trecho adaptado.
- Cada etapa só termina quando o **critério de pronto** foi verificado de verdade (rodando).
- Mudanças no PS2Recomp ficam como **patches ou fork próprio**, documentados,
  para poder atualizar a base depois.
- Atualizar `docs/notas/HISTORICO.md` ao fim de cada etapa (o que foi feito, o que quebrou, próximo passo).

## Etapas

### 0. Congelar a decomp e preparar o repositório
- Mover o plano antigo para `docs/decomp/plano_decomp_antigo.md`. Marcar a decomp como pausada.
- Adicionar o PS2Recomp (submódulo ou fork) e conferir que ele compila no Linux.
- **Pronto quando:** o PS2Recomp compila e roda `--help` (ou equivalente).

### 1. Extrair e analisar o ELF
- Extrair `SLUS_201.74` do disco do usuário (fora do git).
- Rodar o `ps2xAnalyzer` no ELF para gerar o TOML inicial.
- Opcional, mas recomendado: exportar funções do Ghidra (TOML/CSV) para melhorar a lista de
  funções e os pontos de entrada. Os endereços já levantados em `config/` e `pilot/` podem ser
  reaproveitados como lista de funções e nomes.
- Separar no TOML: funções do jogo (0x1201F0 a 0x1D8000 segundo o plano antigo),
  funções do SDK/libs (candidatas a stub ou substituição) e funções a pular.
- **Pronto quando:** existe um TOML coerente e o analisador lista as funções sem erro.

### 2. Recompilar o ELF inteiro
- Rodar o `ps2xRecomp` e gerar o C++ (saída em vários arquivos, para compilar mais rápido).
- Compilar o resultado com Clang ou GCC em 64 bits, ligado ao `ps2xRuntime`.
- Corrigir o que aparecer: instruções não suportadas, saltos indiretos não resolvidos
  (jump tables), código auto-modificável. Cada correção vira entrada no TOML ou patch.
- **Pronto quando:** o executável compila, liga, inicia, e chega a executar o código do jogo
  (mesmo que trave logo depois). Registrar até onde chega.

### 3. Fazer o jogo avançar sem tela
- Depurar até a lógica do jogo rodar: inicialização, carregamento de arquivos, loop principal.
- Implementar ou ajustar as syscalls e os serviços do IOP que o jogo realmente usa
  (arquivos, DMA, timers, threads, semáforos). Usar logs de syscalls não implementadas
  como lista de trabalho, na ordem em que aparecem.
- Leitura de arquivos: direto dos dados extraídos do disco do usuário.
- **Pronto quando:** o jogo roda sem travar por alguns minutos (menu ou corrida), sem saída gráfica,
  e a sequência de chamadas bate com a do PCSX2 nos pontos que você comparar.

### 4. Imagem
- Implementar o GS nativo em Vulkan (ou OpenGL como passo intermediário).
- VU1: começar com interpretador, depois compilar o microcódigo antecipadamente (AOT)
  para os microprogramas que o jogo envia. Isso vem depois do GS básico funcionar.
- **Pronto quando:** o menu e uma corrida aparecem na tela, mesmo com falhas visuais.

### 5. Som, entrada, save, filmes
- Som: SDL3 no lugar do SPU2/AUDIO.IRX.
- Entrada: SDL3.
- Save: arquivo local no lugar do memory card.
- Filmes: decodificador nativo de FLM e IPU.
- **Pronto quando:** dá para jogar uma corrida completa com som e controle.

### 6. Polimento e entrega
- Corrigir bugs visuais e de sincronização, desempenho (otimizações de CPU, VU1 AOT).
- Builds para Linux e Windows, instalador que lê o disco do usuário.
- Opcional: usar a decomp congelada para substituir funções e permitir modificações.
- **Pronto quando:** jogo jogável do começo ao fim nos dois sistemas.

## Riscos conhecidos

- O PS2Recomp se descreve como experimental. Espere corrigir bugs no recompilador e no runtime.
- Saltos indiretos e código carregado dinamicamente (overlays) podem exigir configuração manual
  ou o mecanismo de módulos/overlays do PS2Recomp.
- O GS e o VU1 do PS2 são as partes mais trabalhosas. Não perder tempo com perfeição visual
  antes da etapa 3 estar estável.

## Primeira ação

Ler o README do PS2Recomp, compilar a ferramenta (etapa 0) e rodar o `ps2xAnalyzer` no ELF (etapa 1).
Reportar o que o analisador encontrou antes de seguir para a etapa 2.
