/*
Esse arquivo é parte do compilador da linguagem perdiz.
Copyright (C) 2025  Eduardo Antunes S. Vieira <eduardoantunes986@gmail.com>

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#pragma once

// Sendo bem franco, cabeçalhos vazios me incomodam, então vou preencher esse
// arquivo com uma explicação técnica. Códigos de escape ANSI são um padrão
// ao menos parcialmente reconhecido e implementado pela grande maioria dos
// emuladores de terminal nos dias de hoje. Eles permitem comunicação com tais
// programas de forma geral, para diversos propósitos, e são utilizados
// principalmente para a criação de TUIs (com o uso de bibliotecas como o
// clássico ncurses) e CLIs visualmente enriquecidas, com saídas coloridas e
// etc.. Esse segundo propósito é o que se reflete nesse projeto.

// A grande maioria dos códigos de escape começa com o caractere ESC, cujo
// número na tabela ASCII é 27, frequentemente escrito em octal como 33. Isso
// lhes confere seu nome.

// Códigos de cores ------------------------------------------------------------

// Os códigos de cores são os principais códigos utilizados aqui. Adotamos o
// padrão de 16 cores, onde todos os códigos tem o formato 'ESC' + '[' + bright
// + color + 'm'. Bright pode ser 0 ou 1, e indica o uso de negrito. Color é o
// código numérico da cor; a cor estar no plano de fundo ou afetar a cor do
// texto em si é denotado pelo próprio código em si. Quando um desses códigos
// é emitido, ele altera "permanentemente" as propriedades visuais do texto.
// Tais propriedades podem ser reiniciadas para o que eram antes com o código
// especial RESET, definido como 'ESC' + '[' + 0 + 'm'.

// Aqui, são usados apenas os códigos de foreground, i.e. que afetam a cor do
// texto em si. Todos os códigos são definidos como constantes simbólicas
// equivalentes a strings literais. Isso permite usos como o abaixo:
// printf(COLOR_blue "Mensagem em azul!" COLOR_reset);

#define ESC          "\033"
#define COLOR_reset  ESC "[0m"

#define COLOR_red    ESC "[0;31m"
#define COLOR_green  ESC "[0;32m"
#define COLOR_yellow ESC "[0;33m"
#define COLOR_blue   ESC "[0;34m"

#define COLOR_bright_red    ESC "[1;31m"
#define COLOR_bright_green  ESC "[1;32m"
#define COLOR_bright_yellow ESC "[1;33m"
#define COLOR_bright_blue   ESC "[1;34m"
