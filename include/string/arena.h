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

// "Mas e a arena genérica em data/arena.h?", você talvez se pergunte
// A arena de strings tem uma implementação e interface diferentes das demais

#include "string/view.h"

// Simples arena de strings imutáveis, usada no repositório
typedef struct {
    struct string_region *first, *last;
    int capacity;
} StringArena;

void string_arena_init(StringArena *ar);
void string_arena_free(StringArena *ar);

// Copia o conteúdo de uma string view para uma nova alocação de memória dentro
// da arena. Não acrescenta um byte nulo ao final. Retorna uma nova string view
// que serve de referência permanente para a cópia na arena
StringView string_arena_alloc(StringArena *ar, StringView src);
