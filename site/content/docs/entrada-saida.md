+++
title = 'Entrada e saída'
date = 2025-10-08T09:46:45-03:00
weight = 70
+++

Uma das partes mais importantes de um programa é ler dados do usuário, o que
chamamos de entrada, e escrever dados para que ele os veja, o que chamamos de
saída. Conjuntamente, chamamos essa parte de entrada e saída ou E/S.

## Entrada: funções de leitura

Em perdiz, a entrada de dados é feita por meio de funções que começam com a
palavra `leia`. Cada função destina-se a leitura de um tipo de dado específico,
retornando um valor desse tipo, e nenhuma recebe argumentos. São quatro funções:
`leia_inteiro`, `leia_real`, `leia_caractere` e `leia_linha` (lê um valor do
tipo texto). São utilizadas dessa forma:

```perl
função início() inteiro {
    seja a = leia_inteiro(),
         b = leia_real(),
         c = leia_caractere(),
         d: texto = leia_linha()
    retorne 0
}
```

## Saída: função escreva

Já vimos como é feita a saída de dados: utilizando a função `escreva`. O leitor
atento já terá observado, ao ler a última seção, que se trata de uma função
especial. A maioria das funções espera um número exato de argumentos com tipos
específicos. A função `escreva`, em contraste, é muito mais flexível. Seu
primeiro argumento deve ser um texto, mas após isso, pode receber qualquer
número de argumentos de qualquer tipo, desde que para cada um exista um `{}`
na mensagem fornecida.

A função `escreva` pega os argumentos extras na ordem em que eles são dados e
insere-os na posição dos `{}` correspondentes antes de imprimir a mensagem. Caso
não exista essa correspondência de forma exata (ou seja, mais argumentos do que
`{}` ou vice-versa), um aviso (identificado em amarelo) é gerado.

```perl
seja PI = 3.14159

função início() inteiro {
    # Usando escreva apenas para uma mensagem simples
    escreva("Digite um valor de raio: ")
    seja raio = leia_real()
    seja circumferência = 2 * PI * raio

    # Usando escreva com dois dados a mais
    # NOTA experimente passar menos que dois argumentos ou
    # colocar menos que dois {}, para ver o que acontece
    escreva("Para r = {}, 2πr = {}\n", raio, circumferência)
    retorne 0
}
```
