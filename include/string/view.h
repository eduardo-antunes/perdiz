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

// Define o tipo string view, uma referência imutável a uma string que inclui o
// seu tamanho. Referências desse tipo são usadas constantemente em todo o
// compilador, e geralmente apontam para strings internalizadas em um
// repositório de strings (veja strings/repo.h)

#include <stddef.h>
#include <stdbool.h>

typedef struct {
    const char *text;
    int len;
} StringView;

// Usado para imprimir string views com %s
// Observe que a view deverá apontar para uma string C válida
// Caso esse não seja o caso, utilize %.*s com precisão len
#define SV_fmt(sv) ((sv).text)

StringView sv_init(const char *text, int length);
bool sv_equals(StringView sv1, StringView sv2);

// Conveniência para criação de views de strings terminadas em 0; usa strlen
// para calcular o tamanho. O byte nulo não é incluso
StringView sv_from(const char *text);
