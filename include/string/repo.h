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

// Ao internalizar strings, apenas uma cópia de cada string distinta é mantida.
// Dessa forma, pode-se afirmar que duas strings internalizadas são iguais
// quando seus endereços são iguais - o que é muito mais veloz do que comparar
// seus conteúdos byte a byte. Esse módulo define um repositório de strings,
// uma estrutura de hashset que se destina a esse propósito

#include <stdbool.h>
#include "string/view.h"
#include "string/arena.h"

typedef struct {
    StringArena arena;
    struct hashed_view *contents;
    int count, capacity;
} StringRepo;

void string_repo_init(StringRepo *sr);
void string_repo_free(StringRepo *sr);

// Internaliza uma string view. Copia seus conteúdos para uma alocação na arena
StringView string_repo_get(StringRepo *sr, StringView sv);

// Checa se uma string view está no repositório
bool string_repo_has(const StringRepo *sr, StringView sv);

// Comparação rápida entre duas strings internalizadas
#define sv_interned_equals(sv1, sv2) ((sv1).text == (sv2).text)
