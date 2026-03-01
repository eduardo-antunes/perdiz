+++
title = 'Executando'
date = 2025-09-16T16:07:04-03:00
weight = 20
+++

A linguagem perdiz é uma linguagem __compilada__. Isso significa que precisamos
usar um programa, chamado compilador, para gerar executáveis a partir dos nossos
programas escritos em perdiz. Apenas com o executável em mãos podemos executar
nosso programa. Linguagens como C e C++ também operam dessa forma.

Assim sendo, para executarmos nosso arquivo `ola-mundo.prd`, devemos primeiro
compilá-lo utilizando o compilador perdiz. Isso gera um executável que podemos
rodar.

## Passo a passo

Assumindo que o compilador perdiz já está instalado na sua máquina, podemos
executá-lo usando o comando `perdiz`. Abra o terminal e execute os seguintes
comandos:

```sh
$ perdiz ola-mundo.prd
$ ./ola-mundo
Olá, mundo!
```

O primeiro comando, `perdiz ola-mundo.prd`, compila nosso programa. Caso haja
algum erro no código, uma mensagem explicativa aparece, apontando exatamente
onde e o quê está errado, e nenhum executável é gerado. Como nosso programa está
certo, isso não acontece, e o compilador gera um executável com o mesmo nome do
nosso arquivo, mas sem o `.prd`.

Assim sendo, nosso executável é gerado com o nome `ola-mundo`, e o comando
`./ola-mundo` o executa. E vemos nossa incrível mensagem na tela, como em um
passe de mágica! :)

O restante dessa página detalha como instalar o compilador, e é um pouco mais
técnico. Se você já tem o compilador instalado, sinta-se livre para seguir para
a próxima página.

-------------------------

## Instruções de instalação do compilador

Atualmente, o compilador perdiz funciona apenas em sistemas Linux. Qualquer
distribuição funciona, mas a instalação é mais fácil em sistemas baseados em
Debian, como Ubuntu e Linux Mint. Para esses sistemas, é possível utilizar o
pacote `deb` para instalar o compilador: _link para o pacote deb_.

Para outras distribuições, é necessário fazer a compilação do compilador
(escrito em C) manualmente, seguindo as instruções em: _link para as instruções
de compilação_.
