+++
title = 'Introdução'
date = 2025-09-15T11:22:55-03:00
weight = 10
+++

Aprender programação pela primeira vez pode ser difícil. Estudar os conceitos
básicos de variáveis, condicionais, laços, entre outros, e pegar prática
suficiente com eles para resolver problemas complexos é introduzir-se a uma nova
forma de pensar, o que por, si só, já causa dificuldades.

Para quem não sabe inglês e tem pouca familiaridade com a língua, a tarefa pode
ser ainda mais intimidadora. As linguagens profissionais usadas no ensino, como
C e Java, são totalmente em inglês e, dependendo da plataforma, sequer tratam
questões como acentuação corretamente.

Pensando nisso, a linguagem perdiz é uma linguagem de programação simples,
intuitiva e totalmente em português. Ela permite que o estudante, em especial
aquele sem contato com o inglês, possa aprender sobre programação de uma forma
mais fácil, sem deixar de ver os principais conceitos de linguagens
profissionais.

## Colocando a mão na massa

Agora que você já entende a razão de a linguagem existir, por que não colocar a
mão na massa? Como é tradicional, comecemos com o clássico programa de olá,
mundo:

```perl
função início() inteiro {
    # Olá, leitor!
    escreva("Olá, mundo!\n")
    retorne 0
}
```

Um programa simples como esse já nos permite ver algumas características da
linguagem. A função `início`, que deve ser declarada exatamente dessa forma, é o
ponto de partida de todo programa (se você não sabe o que é uma função, fique
tranquilo; veremos isso em detalhes mais tarde).

Dentro da função `início` fica uma lista de instruções que queremos que sejam
executadas, colocada entre chaves. A primeira instrução do nosso programa é um
comando `escreva`, que serve para escrever texto na tela. Nesse caso, escrevemos
a mensagem `Olá, mundo!`; o `\n` ao final serve para indicar uma quebra de
linha, isto é, um _enter_, ao final da mensagem.

A segunda instrução é uma instrução de retorno, que discutiremos melhor quando
falarmos sobre funções. No momento, apenas aceite que a instrução `retorne 0`
deve sempre aparecer ao final da função `início`.

Os textos que iniciam-se com `#` são comentários. Um comentário sempre se
estende a partir do `#` até o final da linha e pode aparecer em qualquer ponto
do programa. Comentários são usados principalmente para dar explicações ao
leitor sobre o código e não fazem nenhuma diferença na funcionalidade do
programa.

Usando seu editor de texto preferido (as recomendações do autor são o
[notepad++](https://notepad-plus-plus.org/) no Windows e o
[kate](https://kate-editor.org/pt-br/) no Linux), escreva o código do nosso olá,
mundo e salve-o em um arquivo chamado `ola-mundo.prd`. É recomendado usar essa
extensão `.prd` para programas em perdiz, para diferenciá-los de outros tipos de
arquivos.

Temos então nosso primeiro programa em perdiz! Resta saber: como executá-lo?
