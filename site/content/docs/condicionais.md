+++
title = 'Condicionais'
date = 2025-10-08T15:45:58-03:00
weight = 80
draft = true
+++

Iniciamos agora o nosso estudo do chamado __controle de fluxo__. Os programas
que vimos até o momento consistem simplesmente em uma lista de instruções, que
são executadas do início ao fim: o que chamamos de um fluxo de execução simples.

No entanto, para criar algoritmos mais complexos e dinâmicos, podemos controlar
esse fluxo de execução. Isso se dá de duas formas: execução condicional, em que
a execução de algumas instruções está sujeita à satisfação de alguma condição
prévia, e a execução repetida, em que executam-se as mesmas instruções mais de
uma vez. Nas linguagens de programação, incluindo perdiz, essas duas modalidades
se refletem nas estruturas condicionais e de repetição, respectivamente.

Começaremos a discussão pelas estruturas condicionais. Em perdiz, elas são
_se-senão_ e _escolha-caso_.

## _se-senão_

Suponha que estamos escrevendo uma aplicação bancária. Temos à nossa disposição
uma função `pode_sacar`, que recebe um valor real que se deseja sacar e retorna
um valor lógico que diz se esse saque pode ser feito. Para começar nossa
aplicação de forma simples, lemos um valor do usuário e, caso o saque desse
valor seja possível, informamos isso ao usuário. Em perdiz, isso é feito da
seguinte forma:

```perl
função início() inteiro {
    escreva("== Bem-vindo ao banco perdiz ==\n")
    escreva("Digite um valor a sacar: ")
    seja valor_saque = leia_real()

    se pode_sacar(valor_saque) {
        escreva("O saque é possível! Obrigado pela preferência!\n")
    }
    retorne 0
}
```

Isso já nos permite observar alguns pontos importantes:

* Toda estrutura contém um certo bloco de código. Esse bloco deve estar
  delimitado por chaves `{}`. No caso do _se_, o bloco consiste nas instruções
  cuja execução é condicional;
* A condição deve aparecer entre a palavra-chave `se` e o bloco de código;
* __A condição deve ser um valor do tipo lógico!__

O último ponto é possivelmente o mais importante para essa lição. Sempre que
falamos de condição, estamos falando de um valor que deve ser do tipo lógico;
usar um valor de qualquer outro tipo consiste em um erro!

Note que a condição pode ser uma expressão mais complexa, desde que tenha um
resultado lógico. Se o saque só fosse possível quando, além de o retorno de
`pode_sacar` ser verdadeiro, uma variável `cliente_reconhecido` também o fosse,
a condição seria:

```perl
se cliente_reconhecido e pode_sacar(valor_saque)
```

### Cláusula _senão_

É natural querer informar ao usuário também quando ele não puder sacar, para que
ele tome as providências necessárias. Em outras palavras, queremos fazer uma
coisa A quando uma condição é verdadeira e uma coisa B quando a mesma condição é
falsa. Para isso, adicionamos uma cláusula _senão_ à nossa condicional:

```perl
se pode_sacar(valor_saque) {
    escreva("O saque é possível! Obrigado pela preferência!\n")
} senão {
    escreva("Impossível sacar...\n")
}
```

O `senão` deve ser colocado logo após o final do bloco de código do `se` e
seguido por seu próprio bloco de código. Se a condição original for falsa, as
instruções em seu bloco serão executadas em vez das que estão no bloco do `se`.

### Múltiplas condições: cadeia _se-senão_

Agora, queremos tornar nossa pequena aplicação mais sofisticada: quando não for
possível sacar o valor requisitado, checamos se sacar metade é possível,
avisando caso seja. Só avisamos que sacar é impossível quando nem isso é
possível.

Podemos fazer isso combinando `se` e `senão` para utilizar múltiplas condições.
Se a primeira for verdadeira, fazemos uma coisa A. Do contrário, checamos uma
segunda condição; se ela for verdadeira, fazemos uma coisa B. Por fim, se todas
as condições forem falsas, fazemos uma coisa C. Isso é feito da seguinte
maneira:

```perl
se pode_sacar(valor_saque) {
    escreva("O saque é possível! Obrigado pela preferência!\n")
} senão se pode_sacar(valor_saque / 2) {
    escreva("Sacar metade do valor informado é possível\n")
} senão {
    escreva("Impossível sacar...\n")
}
```

Podemos estender isso para qualquer número de condições, simplesmente
adicionando mais clásulas `senão se`:

```perl
se pode_sacar(valor_saque) {
    escreva("O saque é possível! Obrigado pela preferência!\n")
} senão se pode_sacar(valor_saque / 2) {
    escreva("Sacar metade do valor informado é possível\n")
} senão se pode_sacar(valor_saque / 4) {
    escreva("Sacar um quarto do valor informado é possível\n")
} senão {
    escreva("Impossível sacar...\n")
}
```

## _escolha-caso_

Suponha que, na nossa aplicação bancária do último exemplo, queremos oferecer
algumas operações possíveis. Uma forma de fazer o usuário escolher qual operação
usar é escolher um número para a cada uma e pedir que o usuário digite o número
correspondente. Isso poderia ser implementado por uma cadeia _se-senão_:

```perl
escreva("1. Saque\n2. Depósito\nDigite o código da operação desejada: ")
seja n = leia_inteiro()
se n == 1 {
    escreva("Saque escolhido\n")
} senão se n == 2 {
    escreva("Depósito escolhido\n")
} senão {
    escreva("Nenhuma operação corresponde ao número {}\n", n)
}
```

Isso funciona perfeitamente. No entanto, é possível implementar a mesma lógica
de uma forma mais limpa utilizando a estrutura _escolha-caso_:

```perl
escreva("1. Saque\n2. Depósito\nDigite o código da operação desejada: ")
seja n = leia_inteiro()
escolha n {
    caso 1 {
        escreva("Saque escolhido\n")
    }
    caso 2 {
        escreva("Depósito escolhido\n")
    }
    padrão {
        escreva("Nenhuma operação corresponde ao número {}\n", n)
    }
}
```

Após a palavra-chave `escolha`, deve vir uma variável que é denominada _variável
de controle_ da escolha. Seu valor é comparado com o valor que se segue a cada
um dos casos; se for igual, o código daquele caso é executado. Se nenhum valor
for igual, executa-se o caso padrão, marcado pela palavra-chave `padrão`.

### _escolha-caso_ estilo C

A notação apresentada para o _escolha-caso_ utiliza as tradicionais chaves para
delimitar o bloco de código de cada caso. Isso é útil para mostrar de forma mais
clara o que vai em cada caso.

No entanto, o leitor que já tem familiaridade com programação, particularmente
a linguagem C e similares, certamente achará isso estranho. Nessas linguagens, o
equivalente ao _escolha-caso_, denominado _switch-case_, tem uma notação
bastante particular e diferente das demais estruturas.

Para oferecer uma opção mais parecida com essas linguagens, a linguagem perdiz
também tem uma notação de _escolha-caso_ estilo C:

```perl
escreva("1. Saque\n2. Depósito\nDigite o código da operação desejada: ")
seja n = leia_inteiro()
escolha n {
caso 1:
    escreva("Saque escolhido\n")
    pare
caso 2:
    escreva("Depósito escolhido\n")
    pare
padrão:
    escreva("Nenhuma operação corresponde ao número {}\n", n)
}
```

Nesse estilo, o código de cada caso começa com um `:` e segue até a instrução
`pare`, cujo único efeito é encerrar o caso. O caso `padrão` é o único em que o
uso dessa instrução não é necessário. Deixar os casos alinhados com a
palavra-chave `escolha` não é obrigatório nesse estilo; é simplesmente a
preferência de quem escreve ;)

Essa notação é curiosa, mas também muito sucinta e econômica em termos de
espaço. Por isso mesmo ela é quase universal em linguagens de programação
profissionais.

### Casos vazios

Às vezes, queremos que uma mesma coisa seja feita para dois valores diferentes.
Poderíamos, por exemplo, querer cumprimentar o usuário de volta da mesma forma
para várias saudações diferentes da parte dele. Para tanto, podemos utilizar
casos vazios:

```perl
seja saudação = leia_linha()
escolha saudação {
    caso "olá"
    caso "oi"
    caso "hey" {
        escreva("Olá, pessoa educada!\n")
    }
    padrão {
        escreva("Nem me cumprimentou. Mundo terrível\n")
    }
}
```

Um caso vazio pode opcionalmente ser seguido por um `:`; isso é usado
principalmente ao seguir o estilo C, já que o `:` é obrigatório nessa linguagem.
