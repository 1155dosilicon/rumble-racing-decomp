# Como contribuir

A ajuda mais útil agora é **testar e relatar**: até aqui o jogo só rodou em um PC.

## Nada do jogo

Não envie, em issues, comentários ou pull requests:

- a imagem do disco, arquivos de `disc/` ou links para baixá-los
- a pasta do jogo instalado ou o `Rumble Racing.exe`
- código gerado pela tradução (`recomp/output/`)

Relatos e pull requests com esse conteúdo serão apagados. Logs e capturas de tela podem.

## Relatar um problema

1. Veja as [perguntas frequentes](docs/PERGUNTAS.md) e as [issues abertas](../../issues).
2. Copie o `rumble_log.txt` da pasta do jogo antes de abrir o jogo de novo.
3. Preencha o [formulário](../../issues/new/choose). Pista, carro e o que você fazia ajudam muito a repetir o problema.

Conte também se funcionou bem, com o modelo do seu processador.

## Enviar código

1. Comece por [Como funciona](docs/COMO_FUNCIONA.md) e [Compilar do zero](docs/COMPILAR.md).
2. Para mudanças grandes, abra uma issue antes, para combinar.
3. Faça uma mudança por pull request e diga como testou.
4. Mudou algo em `PS2Recomp/`? Atualize o patch, como explica [Compilar do zero](docs/COMPILAR.md#depois-de-mudar-algo).
5. Uma otimização do desenho não pode mudar a imagem: compare com `gs_replay` (veja as [notas](docs/notas/ESTADO.md#como-medir)).

As contribuições entram sob a [GPL-3.0](LICENSE).
