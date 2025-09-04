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

#include <stdarg.h>
#include "string/view.h"

// String estilo std::string
typedef struct {
    char *text;
    int len, capacity;
} String;

void string_init(String *str);
void string_free(String *str);

// Acrescenta um único caractere à string
void string_push(String *str, char ch);

// Acrescenta N caracteres de src à string dinâmica
void string_push_str(String *str, const char *src, int n);

// Fornece uma view para os conteúdos da string dinâmica
StringView string_get(const String *str);

// Apaga os conteúdos da string mantendo a mesma capacidade
void string_clear(String *str);

// Sobreescreve a string dinâmica, estilo sprintf
int string_write(String *str, const char *fmt, ...);

// Escreve ao final da string dinâmica, estilo sprintf
int string_append(String *str, const char *fmt, ...);

// Retorna uma cópia dinamicamente alocada dos conteúdos da string
// NOTA lembre-se de desalocar o resultado usando free_mem no campo text
StringView string_copy(const String *str);
