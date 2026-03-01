# Perdiz

Perdiz é uma linguagem de programação didática em língua portuguesa; uma
alternativa mais moderna a soluções como VisuAlg e Portugol Studio, que são
utilizadas em diversas instituições para o ensino introdutório de programação no
Brasil.

É uma linguagem compilada com verificação estática de tipos. Possui suporte para
tipos homogêneos e heterogêneos, bem como passagem de parâmetros por valor e por
referência. Além disso, também suporta os seguintes recursos avançados, que não
estão presentes na grande maioria das LPs em português:

* **Inferência de tipos**: torna programas com verificação estática menos
  verbosos e mais simples de se escrever, sem sacrificar a verificação em si.
  Encontrada em linguagens como Rust e Haskell;
* **_Strings_ imutáveis**: permitem um modelo conceitual mais simples para a
  manipulação de _strings_. Encontradas em linguagens como python e Java;
* **Parâmetros nomeados**: similar aos _kwargs_ de python. Torna a invocação de
  funções com muitos parâmetros mais legível;
* **Suporte completo à UTF-8**: tanto na camada léxica (em identificadores e
  palavras-chave), o que torna a leitura e a escrita de código mais natural,
  quanto na camada semântica (operações de _strings_ respeitam as
  particularidades da codificação, sem comportamentos surpreendentes);
* **Laço para-cada**: retrito à valores textuais. É uma implementação da
  operação de iteração sequencial de caracteres, a única operação bem definida
  de acesso a caracteres individuais em UTF-8. Permite iteração reversa e
  paralela;
* **Sintaxes alternativas**: o laço _para_ tradicional possui uma sintaxe estilo
  Pascal (similar ao que se encontra no Portugol) e uma estilo C. A estrutura
  _escolha-caso_ também possui uma sintaxe mais didática e uma no estilo C. Isso
  permite variedade nas abordagens de ensino: o professor pode ensinar a sintaxe
  que considera mais produtiva, considerando o contexto do curso.

## Exemplos

### Olá, mundo

```perl
função início() inteiro {
    escreva("Olá, mundo!\n") # um comentário
    retorne 0
}
```

### Fatorial

```perl
função fatorial_recursivo(n: inteiro) inteiro {
    escolha n {
        caso 0
        caso 1 {
            retorne 1
        }
        padrão {
            retorne n * fatorial(n - 1)
        }
    }
    # Também poderia ser escrito como:
    # escolha n {
    # caso 0:
    # caso 1:
    #     retorne 1
    # padrão:
    #     retorne n * fatorial(n - 1)
    # }
}

função fatorial_iterativo(n: inteiro) inteiro {
    seja acc = 1 # tipo é inferido como inteiro
    para i de 2 até n + 1 {
        acc = acc * i
    }
    # Também poderia ser escrito como:
    # para i = 2, i <= n, i = i + 1 {
    #     acc = acc * i
    # }
    retorne acc
}
```

### Estruturas e passagem por referência

```perl
estrutura Pessoa {
    nome: texto,
    idade: inteiro,
    saldo: real,
}

função pode_beber(pessoa: Pessoa) lógico {
    retorne pessoa.idade >= 18
    # Também poderia ser escrito como
    # se pessoa.idade >= 18 {
    #     retorne verdadeiro
    # } senão {
    #     retorne falso
    # }
}

função depósito(pessoa: &Pessoa, quantia: real) {
    pessoa.saldo = pessoa.saldo + quantia
}
```

## Pontos técnicos

O compilador conta com um sistema de diagnósticos bastante robusto para produção
de mensagens de erro e avisos amigáveis e explicativos:

![Diagnósticos do compilador](/static/diags.png)

Para emissão de código de máquina, a linguagem C é utilizada como representação
intermediária, e o compilador C padrão do sistema é invocado de maneira
automática para produzir o binário final. A opção de linha de comando `-C`
permite visualizar o código C produzido.

Finalmente, para distribuição mais fácil, a branch `debian/lastest` possui
arquivos e um script que permitem a fácil geração de pacotes deb, para
instalação em sistemas Debian e derivados (Ubuntu, Linux Mint, etc.).

## _Website_

O diretório `site` contém os arquivos do _website_ da linguagem, que atualmente
não está hospedado, mas pode ser visualizado localmente. É um site estático
gerado com hugo; não é muito estiloso, mas paciência. Ele contém uma série de
tutoriais que explicam programação utilizando a linguagem como instrumento, e
portanto passa pelos principais recursos de Perdiz. É uma ótima maneira de
entender a linguagem.

## Agradecimentos

Desenvolvi esse trabalho ao longo de um ano e meio, primeiro como iniciação
científica e depois como trabalho de conclusão de curso de Ciência da
Computação, na UFV _campus_ Florestal. Sempre achei compiladores um assunto
absolutamente fascinante e esse é o meu primeiro projeto real e completo de um.
Foi um esforço bastante longo e dedicado, mas que eu fico muito feliz e
orgulhoso de ter desenvolvido.

Gostaria de agradecer ao meu orientador, Dr. Daniel Mendes Barbosa, por ter
acreditado na realização desse trabalho e acompanhado todo o seu
desenvolvimento. Sem esse apoio, ele não seria o que é. Gostaria também de
agradecer à UFV, a todos os professores que lá tive, e aos amigos que fiz
durante o curso. Muito obrigado :)
