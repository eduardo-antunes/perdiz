+++
title = 'Tipos de dados'
date = 2025-09-18T14:51:51-03:00
weight = 40
+++

Todo valor em perdiz corresponde a um certo tipo de dados. O valor `10`, por
exemplo, é um número inteiro, e o valor `3.14159`  é um número real. Esses
valores de tipos de dados distintos são representados de maneira diferente na
memória do computador. Por isso, é importante saber quais valores pertencem a
quais tipos, para usá-los de maneira apropriada.

Em perdiz, os tipos de dados são:

* `inteiro`: números inteiros, como `10`, `1000` e `15_000`. É possível usar `_`
  para dividir os dígitos em grupos, o que pode ser usado para facilitar a
  leitura.
* `real`: números de ponto flutuante de precisão dupla (isto é, reais). Alguns
  exemplos são `15.35`, `0.56` e `3_000.14_159`. É usado sempre um ponto decimal
  em vez de uma vírgula; assim, os exemplos correspondem aos números '15,35',
  '0,56' e '3000,14159'.
* `lógico`: esse tipo só possui dois valores, `verdadeiro` e `falso`.
* `caractere`: caracteres em geral. Isso inclui letras, dígitos e caracteres
  especiais, que começam com `\`. Devem ser colocados entre aspas simples.
  Exemplos: `a`, `b`, `ã`, `ç`, `0` e `\n` (_enter_).
* `texto`: sequências de caracteres. Valores de texto devem aparecer entre aspas
  duplas. Exemplo: `"Olá, mundo!"`.

__Toda variável tem um tipo específico, e só pode armazenar valores daquele
tipo de dados__.

## Declarando o tipo de uma variável

Normalmente, não é preciso informar o tipo de uma variável ao declará-la. O tipo
é _inferido_ automaticamente do valor inicial dado a ela. Assim:

```perl
função início() inteiro {
    # a tem tipo inteiro
    seja a = 10
    # b tem tipo real
    seja b = 0.5
    # c tem tipo lógico
    seja c = falso
    # d tem tipo caractere
    seja d = 'ç
    # e tem tipo texto
    seja e = "ç"
    retorne 0
}
```

No entanto, podemos declarar o tipo explicitamente colocando um `:` após o nome
da variável, seguido pelo tipo. Isso pode aumentar a clareza do código em certos
casos. Também pode ser útil caso uma variável real comece com um valor inteiro.

Declarar o tipo explicitamente também permite que o valor inicial seja omitido,
mas isso faz com que a variável contenha, inicialmente, "lixo de memória", isto
é, um valor arbitrário. É recomendado sempre passar um valor inicial. Não é
permitido omitir o valor inicial para constantes, mesmo que o tipo seja
especificado.

```perl
função início() inteiro {
    seja condição: lógico = verdadeiro
    # a tem tipo inteiro como antes
    seja a: inteiro = 10
    # b tem tipo real
    seja b: real = 10
    # c também tem tipo real
    seja c = 10.0

    # Nesse caso, a variável precisão contém lixo de
    # memória! Não dá para # saber qual valor será impresso.
    # Provavelmente, um valor diferente será escrito a cada
    # execução
    seja precisão: real
    escreva("Lixo de memória: {}", precisão)
    retorne 0
}
```

Na declaração de `b` vemos um comportamento interessante: __o tipo real contém o
tipo inteiro__. Podemos passar para uma variável de tipo real um valor inteiro e
ele é automaticamente convertido em um valor real. O mesmo vale em atribuições.

## Atribuições

Atribuições devem respeitar o tipo da variável sendo atribuída. Assim sendo:

```perl
função início() inteiro {
    seja precisão = 25.3 # real
    # Erro! Tipo incorreto
    precisão = "muito preciso"
    retorne 0
}
```
