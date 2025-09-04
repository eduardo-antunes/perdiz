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

#include "sym.h"
#include "string/view.h"

// Um escopo individual consiste em um hashmap simples de amarrações. Os ponteiros
// para os nomes internalizados são usados como se fossem os hashes, o que é
// inortodoxo, mas poupa trabalho. Isso funciona porque, como consequência da
// internalização, os ponteiros são estáveis e únicos

typedef struct {
    struct scope_bind *bindings;
    int count, capacity;
} Scope;

void scope_init(Scope *s);
void scope_free(Scope *s);

// Retorna o símbolo correspondente ao nome dado ou NO_SYMBOL, caso a devida
// amarração não exista nesse escopo
Symbol scope_get(Scope *s, StringView name);

// Insere uma amarração em um escopo
void scope_insert(Scope *s, StringView name, Symbol sym);
