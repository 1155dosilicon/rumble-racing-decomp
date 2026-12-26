# Perguntas frequentes

## Instalação

### Onde baixo o jogo?
Aqui, não. O instalador precisa da imagem do seu próprio disco. Veja [O disco](DISCO.md).

### O instalador recusou a minha imagem
A mensagem diz o motivo:

| Mensagem | O que fazer |
|---|---|
| "Não consegui ler a imagem" | O arquivo está incompleto ou não é uma imagem de disco. Copie o disco de novo |
| "Este disco não é a versão suportada" | É outra região ou uma cópia modificada. Só serve a [`SLUS-201.74`](DISCO.md) |
| "A imagem está compactada" | Converta ou extraia para `.iso` ou `.bin` |

### Por que a instalação demora e usa tanto o processador?
Porque o jogo é traduzido e compilado no seu PC. Distribuir o programa já pronto seria distribuir o código do jogo.

### O Windows ou o antivírus reclamou
O instalador não tem assinatura digital, que é paga, e traz um compilador, o que alguns antivírus estranham. No aviso do Windows, use
*Mais informações → Executar assim mesmo*. Baixe sempre pela página de [Releases](../../../releases), que traz o SHA-256 do
arquivo para você conferir.

### A instalação falhou
O motivo fica em `instalacao.log`, na pasta que você escolheu. Anexe esse arquivo ao [relato](../../../issues/new/choose). Ele pode
mostrar o seu nome de usuário do Windows: apague antes, se quiser.

## Jogo

### Isto é um emulador?
Não no sentido comum. O programa principal do jogo é traduzido antes, uma vez só, e vira um programa de Windows. O chip de
som e o de vídeo do PS2 ainda são imitados enquanto você joga. Veja [Como funciona](COMO_FUNCIONA.md).

### O jogo está lento
O desenho ainda é todo feito pelo processador, então a placa de vídeo quase não ajuda. Feche outros programas pesados: até um vídeo
no navegador atrapalha em um processador de 4 núcleos. Se continuar, relate a pista, o carro e o seu processador.

### Dá para jogar em resolução maior ou em tela larga?
Ainda não. Isso depende de passar o desenho para a placa de vídeo.

### Onde fica o save?
Em `disc\mc0`, na pasta do jogo. Copie essa pasta para fazer uma cópia de segurança. Para salvar no jogo: *Game Options → Load and
Save → Memory Card (PS2) → Save*.

### Atualizar apaga o save?
Não, se você instalar na mesma pasta. Mesmo assim, guarde uma cópia: isto é uma alpha.

### Meu controle não funciona
Só controles compatíveis com XInput (os de Xbox e os que imitam um) foram previstos. Outros podem precisar de um programa que os
apresente como controle de Xbox.

### Funciona em Linux, Steam Deck ou Mac?
Não há versão para eles, e o instalador não foi testado no Wine nem no Proton.

## Projeto

### Posso mandar a pasta do jogo pronta para um amigo?
Não. Ela contém o código e os arquivos do jogo. Mande o link do instalador.
