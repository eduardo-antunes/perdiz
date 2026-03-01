# Site da linguagem perdiz

O site consiste, essencialmente, em uma página de apresentação e em uma
sequência de tutoriais que visam ensinar ao estudante conceitos básicos de
programação por intermédio da linguagem perdiz. É razoavelmente agrádavel aos
olhos e, mais importante que isso, responsivo e acessível.

O site é estático e é gerado utilizando a ferramenta [hugo](https://gohugo.io/).
Ele permite que praticamente todo o conteúdo seja escrito em markdown, o que é
evidentemente muito mais agradável do que escrever o html diretamente. Alguns
comandos úteis para o desenvolvedor são:

```sh
$ hugo                       # compila o html do site
$ hugo --cleanDestinationDir # limpa o site compilado
$ hugo server -DF --noHTTPCache # executa um servidor simples para teste do site
$ hugo content new docs/A.md    # cria uma nova página de documentação chamada A
```
