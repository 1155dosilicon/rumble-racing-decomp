# O disco

## Versão aceita

Só a versão americana: ***Rumble Racing* (USA), `SLUS-201.74`**, sem modificações. O código aparece na capa e no disco como
`SLUS-20174`. Versões de outras regiões e discos com patch são recusados.

## Formatos

| Formato | Aceito |
|---|---|
| `.iso` | Sim |
| `.bin`, com ou sem `.cue` | Sim |
| `.chd`, `.cso`, `.zso`, `.gz`, `.zip`, `.7z`, `.rar` | Não. Converta ou extraia antes |

## Criar a imagem a partir do seu disco

O jogo veio em **CD**, não em DVD. Um leitor de CD ou DVD comum de PC serve.

1. Instale um programa que copie discos, como o [ImgBurn](https://www.imgburn.com).
2. Coloque o disco e escolha criar um arquivo de imagem a partir dele (*Create image file from disc*).
3. Salve. O resultado será um `.iso` ou um par `.bin` e `.cue`.
4. No instalador, escolha o `.iso`, o `.bin` ou o `.cue`.

Se a leitura der erro, limpe o disco e tente uma velocidade menor. Não ajudamos a encontrar cópias do jogo para baixar.

## Conferir a imagem

O instalador confere sozinho o programa principal do jogo. Se quiser comparar o arquivo todo, estes são os valores da
cópia usada no desenvolvimento:

| Arquivo | Tamanho (bytes) | SHA-1 |
|---|---|---|
| `.bin` (setores de 2352 bytes) | 601.453.440 | `6547381e6056c6cb9262a77e44a03bba1aa067bb` |
| `.iso` (setores de 2048 bytes) | 523.714.560 | `3b687b4f1c20ba7a1ad1c4ac5dcbdf5b142e48fb` |
| `SLUS_201.74`, dentro do disco | 979.560 | `877be26612f103fb7b9a42ec9329753c3f23921b` |

O instalador só exige o último. Para calcular no PowerShell: `Get-FileHash "arquivo.bin" -Algorithm SHA1`.
Uma imagem com outro valor pode funcionar, se a diferença não estiver nos arquivos do jogo.
