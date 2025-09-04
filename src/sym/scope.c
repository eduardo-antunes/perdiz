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

#include <stddef.h>

#include "sym.h"
#include "sym/scope.h"

#include "string/view.h"
#include "string/repo.h"
#include "utils/memory.h"

typedef struct scope_bind {
    StringView name; // internalizado
    Symbol sym;
} ScopeBind;

#define INITIAL_CAP   32
#define GROWTH_FACTOR 2

// Aloca um vetor de bindings vazias
static ScopeBind *get_bindings(int capacity) {
    ScopeBind *b = get_array_mem(capacity, sizeof(ScopeBind));
    for(int i = 0; i < capacity; ++i)
        b[i].name.text = NULL;
    return b;
}

// Aloca capacidade inicial do escopo
static void alloc(Scope *s) {
    s->bindings = get_bindings(INITIAL_CAP);
    s->capacity = INITIAL_CAP;
}

// Encontra o índice apropriado para a inserção da string view
static int find_index(ScopeBind *bindings, int capacity, StringView name) {
    int index = (int)((size_t)(name.text) & (capacity - 1));
    // Endereçamento aberto com prova linear
    while(bindings[index].name.text != NULL) {
        if(sv_interned_equals(name, bindings[index].name))
            return index;
        index += 1;
        if(index >= capacity) index = 0;
    }
    return index; // amarração vazia
}

// Aumenta a capacidade de memória do escopo
static void expand(Scope *s) {
    int cap = s->capacity * GROWTH_FACTOR;
    ScopeBind *new_bindings = get_bindings(cap);

    // Reinserção de chaves com a nova capacidade
    for(int i = 0; i < s->capacity; ++i) {
        if(s->bindings[i].name.text == NULL) continue; // vazio
        int index = find_index(new_bindings, cap, s->bindings[i].name);
        new_bindings[index] = s->bindings[i];
    }
    free_mem(s->bindings);
    s->bindings = new_bindings;
    s->capacity = cap;
}

#undef INITIAL_CAP
#undef GROWTH_FACTOR

// -----------------------------------------------------------------------------

void scope_init(Scope *s) {
    s->bindings = NULL;
    s->count = s->capacity = 0;
}

void scope_free(Scope *s) {
    free_mem(s->bindings);
    scope_init(s);
}

Symbol scope_get(Scope *s, StringView name) {
    if(s->capacity == 0) alloc(s);
    int index = find_index(s->bindings, s->capacity, name);
    if(s->bindings[index].name.text == NULL) return NO_SYMBOL;
    return s->bindings[index].sym;
}

void scope_insert(Scope *s, StringView name, Symbol sym) {
    if(s->capacity == 0) alloc(s);
    int index = find_index(s->bindings, s->capacity, name);
    if(sv_interned_equals(name, s->bindings[index].name)) {
        s->bindings[index].sym = sym;
        return;
    }

    if(s->count + 1 >= s->capacity / 2) {
        expand(s);
        index = find_index(s->bindings, s->capacity, name);
    }
    s->count += 1;
    s->bindings[index] = (ScopeBind) { .name = name, .sym = sym };
}
