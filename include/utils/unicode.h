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

// Utilitários para a manipulação de Unicode, com foco específico na codificação
// utf-8, o padrão adotado pelo compilador. É implementado sobre uma biblioteca
// específica, mas isola-a do restante do código

#include <stdint.h>
#include <stdbool.h>

typedef int32_t ch32;  // codepoint do Unicode ("caractere de 32 bits")
typedef long utf8_err; // códigos de erro da biblioteca interna

// Codepoints são codificados em utf-8 como sequências de bytes de tamanho
// variável. Inteligentemente, porém, o primeiro byte em cada sequência te
// diz exatamente qual é o tamanho; é o que essa função faz
int unicode_len_utf8(char ch);

// Fornece o primeiro codepoint da string dada, retornando 0 caso ok
utf8_err unicode_get(const char *text, ch32 *c);

// Retorna quantos codepoints há na string
int unicode_count(const char *text);

// Converte um codepoint em uma sequência de bytes em utf-8, que pode ser
// impressa (é terminada com o caractere nulo corretamente). Retorna quantos
// bytes foram escritos
int unicode_encode_utf8(ch32 c, char enc[5]);

// Retorna a mensagem de erro para o código de erro dado
const char *unicode_error_msg(utf8_err error_code);

// Testes simples --------------------------------------------------------------

bool unicode_alpha(ch32 c);
bool unicode_upper(ch32 c);
bool unicode_lower(ch32 c);
