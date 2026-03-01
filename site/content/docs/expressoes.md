+++
title = 'Expressões e operadores'
date = 2025-09-19T11:27:39-03:00
weight = 50
+++

Em todos os lugares onde um valor é esperado, podemos escrever uma expressão que
efetue algum cálculo. Para isso, combinamos valores (os operandos) por meio de
operações representadas por operadores:

```perl
função início() inteiro {
    # 10 e 20 são operandos, + é operador
    seja x = 10 + 20
    # 3, 4 e 5 são operandos, + e * são operadores
    x = (3 + 4) * 5
    # escreve 60
    escreva("{}\n", x)
    retorne 0
}
```

Existem três tipos de operadores: aritméticos, relacionais, e lógicos. Cada
operador espera que seus operandos tenham tipos de dados específicos e tem como
resultado um tipo de dados específico também.

## Operadores aritméticos

Os operadores aritméticos correspondem às quatro operações básicas: adição,
subtração, multiplicação e divisão. Cada um deles aceita tanto operandos reais
quanto inteiros.

Para adição, subtração e multiplicação, se um dos operandos for real, o
resultado será real também. Se ambos os operandos forem inteiros, o resultado
será inteiro. Já a divisão se apresenta em duas formas: divisão real
(resultado sempre real) e divisão inteira (resultado sempre inteiro).

```perl
função início() inteiro {
    seja A = 11 + 2,  # A = 13
         B = 11 - 2,  # B = 9
         C = 11 * 2,  # C = 22
         D = 11 / 2,  # D = 5.5
         E = 11 // 2, # E = 5
    retorne 0
}
```

Todas essas operações são binárias, isto é, trabalham com dois operandos. Existe
também uma operação unária (um único operando), a negação aritmética, denotada
pelo sinal de `-`. Ela basicamente consiste em multiplicação por `-1`, sendo
usada para denotar números negativos como `-5`. O operando deve sempre aparecer
à sua direita.

## Operadores relacionais

Os operadores relacionais são as comparações usuais: menor que `<`, menor ou
igual `<=`, maior que `>`, maior ou igual `>=`, igual `==` e diferente `!=`. O
operador de igual consiste em dois sinais de igual para que não haja confusão
com a atribuição.

Todos os operadores relacionais funcionam com números, e são capazes de comparar
números reais com números inteiros (convertendo-os para real). Os operadores de
igual e diferente também funcionam para caracteres, textos e valores lógicos.

Todos os operadores relacionais produzem valores lógicos.

```perl
função início() inteiro {
    # A é falso, B é verdadeiro
    seja A: lógico = "Olá" != "saudações",
         B: lógico = 3 < 5
    retorne 0
}
```

## Operadores lógicos

Os operadores lógicos operam sobre valores lógicos e produzem resultados
lógicos. Correspondem às três operações fundamentais da álgebra _booleana_:
negação `não`, conjunção `e` e disjunção `ou`. Seu funcionamento pode ser
resumido pela clássica tabela abaixo.

| A          | B          | não A      | A e B      | A ou B     |
|------------|------------|------------|------------|------------|
| verdadeiro | verdadeiro | falso      | verdadeiro | verdadeiro |
| verdadeiro | falso      | falso      | falso      | verdadeiro |
| falso      | verdadeiro | verdadeiro | falso      | verdadeiro |
| falso      | falso      | verdadeiro | falso      | falso      |

Note que o `não` é unário e as demais operações são binárias.

## Regras de precedência

As regras de precedência entre os operadores determinam a ordem em que eles
são avaliados em expressões que os combinam. Na tabela abaixo, aqueles que têm
um valor numérico de precedência são avaliados primeiro.

| Precedência | Operadores             |
|-------------|------------------------|
| 1           | `-` (unário) `não`     |
| 2           | `*` `/` `//`           |
| 3           | `+` `-`                |
| 4           | Operadores relacionais |
| 5           | `e` `ou`               |

Como na matemática comum, podemos usar parênteses para controlar a precedência
diretamente. Assim, em `3 * (4 + 5)`, a adição será avaliada primeiro.

Quando mais de um operador unário é aplicado a uma expressão, eles são avaliados
da direita para a esquerda. Quando operadores binários de mesma precedência são
usados em sequência, eles são executados na ordem em que aparecem (esquerda para
a direita).
