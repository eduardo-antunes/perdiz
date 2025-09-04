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

#include <stdio.h>
#include <string.h>
#include <stdarg.h>

#include "utils/memory.h"
#include "string/core.h"
#include "string/view.h"

void string_init(String *str) {
    str->text = NULL;
    str->len = str->capacity = 0;
}

void string_free(String *str) {
    free_mem(str->text);
    string_init(str);
}

#define INITIAL_CAP   32
#define GROWTH_FACTOR 2

// Aumenta a string pelo fator de crescimento, garantindo que a capacidade
// final seria maior que a capacidade fornecida
static void string_grow(String *str, int least_capacity) {
    if(str->capacity >= least_capacity) return;
    int cap = (str->capacity == 0) ? INITIAL_CAP
        : str->capacity * GROWTH_FACTOR;
    while(cap < least_capacity) cap *= GROWTH_FACTOR;
    str->text = realloc_mem(str->text, cap, sizeof(char));
    str->capacity = cap;
}

#undef INITIAL_CAP
#undef GROWTH_FACTOR

void string_push(String *str, char ch) {
    if(str->len + 1 > str->capacity)
        string_grow(str, str->len + 1);
    str->text[str->len++] = ch;
}

void string_push_str(String *str, const char *src, int n) {
    if(str->len + n > str->capacity)
        string_grow(str, str->len + n);
    memcpy(&str->text[str->len], src, n);
    str->len += n;
}

StringView string_get(const String *str) {
    return sv_init(str->text, str->len);
}

void string_clear(String *str) {
    str->len = 0;
}

int string_write(String *str, const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    // Para garantir que a escrita tenha sucesso, um truque clássico:
    // executamos primeiro uma "escrita" fictícia, para calcular quantos bytes
    // serão necessários e então alocamos memória suficiente, caso necessário
    int n = vsnprintf(NULL, 0, fmt, args);

    string_grow(str, n); // garantimos capacidade suficiente
    va_start(args, fmt); // reiniciamos a lista de argumentos após o uso
    vsnprintf(str->text, str->capacity, fmt, args);
    str->len = n;
    va_end(args);
    return n;
}

int string_append(String *str, const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    // Para garantir que a escrita tenha sucesso, um truque clássico:
    // executamos primeiro uma "escrita" fictícia, para calcular quantos bytes
    // serão necessários e então alocamos memória suficiente, caso necessário
    int n = vsnprintf(NULL, 0, fmt, args);

    string_grow(str, str->len + n); // garantimos capacidade suficiente
    va_start(args, fmt); // reiniciamos a lista de argumentos após o uso
    vsnprintf(&str->text[str->len], str->capacity - str->len, fmt, args);
    str->len += n;
    va_end(args);
    return n;
}

StringView string_copy(const String *str) {
    char *copy = get_array_mem(str->len + 1, sizeof(char));
    memcpy(copy, str->text, str->len * sizeof(char));
    copy[str->len] = '\0'; // só para garantir
    return sv_init(copy, str->len);
}
