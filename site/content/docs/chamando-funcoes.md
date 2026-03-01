+++
title = 'Chamando funções'
date = 2025-10-03T15:12:02-03:00
weight = 60
+++

Uma função é simplesmente uma unidade de comportamento no programa. Em outras
palavras, uma função é algo que faz alguma coisa específica. Chamar uma função
significa utilizar esse comportamento. Já utilizamos uma sem saber: a função
`escreva`, cujo comportamento é escrever mensagens e dados na tela. Ao longo
desse manual, usaremos ainda várias outras.

Para chamar uma função, devemos, escrever seu nome seguido por parênteses `()`.
Entre os parênteses podemos colocar uma lista de valores separados por vírgula;
estes são os chamados argumentos da função. Cada função espera uma certa
quantidade de argumentos com tipos de dados pré-definidos, e usá-la
incorretamente (especificando o número errado de argumentos e/ou argumentos com
tipos errados) impede que o programa compile. O compilador emite uma mensagem de
erro apontando exatamente onde o uso foi incorreto. A maioria das funções também
retorna um valor de determinado tipo, o que permite que sejam usadas em
expressões.

Como exemplo, suponhamos que uma função `calcula` espere um argumento real, um
lógico e um texto, e retorne um valor inteiro. Ela deveria ser usada da seguinte
forma:

```perl
função início() inteiro {
    # Tudo ok
    seja a: inteiro = calcula(0.5, falso, "mensagem")
    # Erro: tipo de retorno é inteiro!
    seja b: lógico = calcula(0.5, falso, "mensagem")
     # Erro: argumentos de tipos errados
    seja c = calcula("mensagem", 0.5, falso)
    # Erro: faltaram argumentos
    seja d = calcula(0.5, falso)
    # Tudo ok, retorno é descartado
    calcula(0.5, falso, "mensagem")
    retorne 0
}
```

Veremos que é possível criar nossas próprias funções. De fato, todo programa
envolve a criação da função `início`, que é especial por ser o ponto de partida
dos programas.
