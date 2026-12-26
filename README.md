<div align="center">

# Rumble Racing no PC

**O *Rumble Racing* do PlayStation 2 rodando direto no Windows, por recompilação estática.**

[**Baixar**](../../releases) · [Como instalar](#como-instalar) · [Perguntas frequentes](docs/PERGUNTAS.md) · [Relatar um problema](../../issues/new/choose) · [Documentação](docs/README.md)

![Corrida na True Grits](docs/imagens/corrida.jpg)

</div>

> [!IMPORTANT]
> **O jogo não vem junto.** Você precisa da imagem do seu próprio disco: *Rumble Racing* (USA), `SLUS-201.74`.
> Este é um projeto de fã, sem relação com a Electronic Arts.

O programa do PS2 é traduzido para C++ e compilado como um programa de Windows, ligado a um runtime que faz o papel do
console. Não é um emulador de uso geral: só roda este jogo. [Como funciona](docs/COMO_FUNCIONA.md).

| | | |
|---|---|---|
| ![Menu principal](docs/imagens/menu.jpg) | ![Escolha do carro](docs/imagens/carros.jpg) | ![Manobras](docs/imagens/manobras.jpg) |
| Menu principal | Escolha do carro | Manobras |

## O que esperar

Esta é a **alpha 0.1**, a primeira versão pública. Dá para jogar, mas espere defeitos.

| | Estado |
|---|---|
| Menus e corridas | Funcionam. Corridas inteiras foram testadas em poucas pistas; as 15 abriram e rodaram em trechos curtos |
| Som | Música, motor e efeitos funcionam; falta o reverb |
| Vídeos e memory card | Funcionam |
| Controle | Teclado e controle de Xbox (XInput). A vibração ainda não foi testada em um controle físico |
| Velocidade | Perto da original em um Xeon E3-1270 v2 (4 núcleos, 2012); cai com muitos efeitos na tela |
| 2 jogadores | Funciona, com quedas nos trechos pesados |
| Campeonato | Avança entre as provas; uma copa inteira ainda não foi testada |
| Imagem | Resolução original, desenhada pelo processador. Há pequenos defeitos: pontos brancos nos vidros e texto cortado no rodapé dos menus |

Até agora só foi testado em um PC. Se você testar no seu, [conte como foi](../../issues/new/choose).

## Como instalar

**Você precisa de:**

- Windows 10 (1903 ou mais novo) ou Windows 11, de 64 bits
- Processador com SSE4.1
- 2,5 GB livres durante a instalação (600 MB depois)
- A imagem do seu disco em `.iso`, `.bin` ou `.cue`. [Como criar a partir do disco](docs/DISCO.md)

**Passos:**

1. Baixe o instalador em [Releases](../../releases).
2. Abra e escolha a imagem do disco.
3. Clique em **Instalar** e espere. Leva cerca de 3 minutos no Xeon citado acima e mais em um PC mais lento.
4. Clique em **Jogar**.

![Janela do instalador](docs/imagens/instalador.png)

O instalador não tem assinatura digital, então o Windows pode mostrar um aviso: *Mais informações → Executar assim mesmo*.

**Atualizar:** instale a versão nova na mesma pasta. O save é mantido.
**Desinstalar:** apague a pasta do jogo e o atalho. O save fica em `disc\mc0`.

## Controles

| PS2 | Teclado |
|---|---|
| Direcional | Setas ou WASD |
| ✕ (acelerar, confirmar) | X ou Espaço |
| ○ | C ou Esc |
| □ | Z ou Num 0 |
| △ (voltar nos menus) | V ou Num 1 |
| L1 / R1 | Q / E |
| L2 / R2 | Shift esquerdo / Shift direito |
| Start / Select | Enter / Tab |

**F11** liga e desliga a tela cheia.

## Achou um problema?

Veja as [perguntas frequentes](docs/PERGUNTAS.md) e, se não resolver, [abra um relato](../../issues/new/choose). O
formulário pede o `rumble_log.txt` da pasta do jogo: copie esse arquivo **antes de abrir o jogo de novo**, porque ele é
reescrito a cada vez.

## Para quem programa

- [Compilar do zero](docs/COMPILAR.md)
- [Como funciona por dentro](docs/COMO_FUNCIONA.md)
- [Como contribuir](CONTRIBUTING.md)

## O que está e o que não está aqui

| | |
|---|---|
| **Está aqui** | O código do port, as mudanças no PS2Recomp, as ferramentas, o instalador e algumas capturas de tela |
| **Não está aqui** | Nenhum arquivo do disco, código traduzido do jogo ou save |
| **É criado no seu PC** | O jogo traduzido e compilado a partir do seu disco. É só para o seu uso: não distribua |

## Créditos e licença

- [PS2Recomp](https://github.com/ran-j/PS2Recomp), de ran-j e colaboradores: o tradutor e o runtime em que tudo se apoia
- [raylib](https://www.raylib.com), [FFmpeg](https://ffmpeg.org) e [LLVM](https://llvm.org) (llvm-mingw): janela, vídeos e compilador

As licenças do que vai no instalador ficam na pasta `licencas` do jogo instalado.

O código deste projeto está sob a [GPL-3.0](LICENSE), a mesma licença do PS2Recomp. *Rumble Racing* e suas marcas pertencem à
Electronic Arts, que não apoia nem participa deste projeto.
