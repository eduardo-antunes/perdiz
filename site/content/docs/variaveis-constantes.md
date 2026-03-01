+++
title = 'Variáveis e constantes'
date = 2025-09-16T16:29:54-03:00
weight = 30
+++

Variáveis são um conceito básico de qualquer linguagem de programação. Você pode
pensar nelas como caixinhas (ou áreas de memória) que guardam um certo valor
específico. Esse valor pode então ser alterado e modificado conforme a
necessidade.

## Declarações

Em perdiz, variáveis devem ser declaradas antes de serem usadas. Você pode
pensar na declaração como "criar" uma variável. Isso é feito usando a
palavra-chave `seja`, seguida pelo nome da variável, um sinal de igual e o valor
que será atribuido a ela. Por exemplo:

```perl
função início() inteiro {
    seja x = 10
    escreva("O valor de x é: {}\n", x)
    retorne 0
}
```

Nesse programa, a variável `x` é declarada com o valor `10`. Podemos escrever
esse valor na tela colocando um par de chaves dentro da mensagem da função
`escreva` e colocando o nome da variável após essa mensagem, separando-os com
uma vírgula. Assim, nosso programa imprime `10` na tela.

O nome de uma variável deve começar com uma letra ou `_` e pode então ser
seguido por qualquer quantidade de letras, dígitos e `_`. Assim,
`valor_inicial`, `sapatos_tamanho36` e `Precisão` são todos exemplos de nomes
válidos. Observe que acentos e caracteres especiais são permitidos!

Outra característica importante, que também ocorre na maioria das linguagens de
programação, é que a linguagem perdiz é sensível à capitalização das letras.
Assim, `precisão` e `Precisão` são nomes diferentes.

Não repita o mesmo nome para mais de uma variável dentro de um mesmo par de
chaves! Enquanto fazemos programas simples como este, isso significa não repetir
nenhum nome de variável de forma alguma. Na seção sobre escopos, veremos que há
um pouco mais de flexibilidade quanto a isso.

### Constantes

Às vezes, queremos usar uma variável cujo valor não possa mudar. Isso é muito
útil quando temos, por exemplo, constantes matemáticas; é até perigoso permitir
que seu valor seja livremente alterado, pois isso pode causar erros.

Essas variáveis especiais que não podem ser alteradas são chamadas constantes.
Para declarar uma constante, basta usar um nome de variável que contenha apenas
letras maiúsculas, dígitos e `_`. Assim, nomes como `PI` e `TAXA_DE_CONVERSÃO2`
são nomes válidos de constantes.

Diferente de variáveis, é possível declarar constantes fora de qualquer função
sem gerar nenhum tipo de erro ou aviso:

```perl
seja PI = 3.14159

função início() inteiro {
    escreva("O valor de π é: {}\n", PI)
    retorne 0
}
```

### Declaração múltipla

Podemos declarar mais de uma variável com um único comando `seja` da seguinte
forma:

```perl
função início() inteiro {
    seja x = 10, mensagem = "Olá!", PI = 3.14159
    escreva("{} {} {}\n", x, mensagem, PI)
    retorne 0
}
```

## Atribuições

Podemos alterar o valor de uma variável colocando, em uma linha separada, o nome
da variável, um sinal de igual e o seu novo valor:

```perl
função início() inteiro {
    seja x = 10
    x = 20
    # Imprime 20
    escreva("{}\n", x)

    # Constante nova
    seja CONSTANTE = 2500
    # Erro! Não é válido alterar o valor de uma constante
    CONSTANTE = 56
    retorne 0
}
```
