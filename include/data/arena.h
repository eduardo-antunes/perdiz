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

// sem guardas de inclusão
// arena.h: alocador de memória estilo arena

// Constantes obrigatórias:
// * ARENA_name -> nome do tipo arena
// * ARENA_type -> tipo interno da arena
// * ARENA_(name) -> usada para prefixar nomes

// Constantes opcionais:
// * ARENA_decl -> inclui a declaração
// * ARENA_impl -> inclui a implementação
// * ARENA_initial_cap -> capacidade inicial (32)
// * ARENA_elem_init(e) -> usada para inicializar elementos
// * ARENA_elem_free(e) -> usada para desalocar elementos

#if defined(ARENA_name) && defined(ARENA_type) && defined(ARENA_)
#if defined(ARENA_decl) || defined(ARENA_impl)

#include <stdbool.h>

#define ARENA_region ARENA_(region)
#define ARENA_iter   ARENA_(iter)

#ifdef ARENA_decl

// Região de memória da arena
typedef struct {
    struct ARENA_region *first, *last;
    int count, capacity;
} ARENA_name;

// Iterador sobre os elementos da arena
typedef struct {
    struct ARENA_region *ptr;
    int i;
} ARENA_iter;

#endif

void ARENA_(init)(ARENA_name *ar);
void ARENA_(free)(ARENA_name *ar);

// Aloca um novo objeto do tipo ARENA_type na arena
ARENA_type *ARENA_(new)(ARENA_name *ar);

// Desaloca os últimos N objetos da arena
void ARENA_(pop)(ARENA_name *ar, int n);

// Retorna um iterador para o início da arena
ARENA_iter ARENA_(iter_begin)(const ARENA_name *ar);

// Retorna o elemento atual e avança o iterador para o próximo elemento
ARENA_type *ARENA_(iter_next)(ARENA_iter *iter);

// Checa se o iterador chegou ao fim
bool ARENA_(iter_end)(const ARENA_iter *iter);

#endif // declaração

// Implementação ---------------------------------------------------------------

#ifdef ARENA_impl

#include "utils/memory.h"

typedef struct ARENA_region {
    struct ARENA_(region) *prev, *next;
    int count, capacity;
    ARENA_type contents[];
} ARENA_region;

static ARENA_region *ARENA_(region_new)(int capacity) {
    ARENA_region *r = get_mem(sizeof(ARENA_region)
            + capacity * sizeof(ARENA_type)); // membro vetorial flexível
    r->prev = r->next = NULL;
    r->capacity = capacity;
    r->count = 0;
    return r;
}

static void ARENA_(region_free)(ARENA_region *r) {
# ifdef ARENA_elem_free
    for(int i = 0; i < r->count; ++i)
        ARENA_elem_free(&r->contents[i]);
# endif
    free_mem(r);
}

// -----------------------------------------------------------------------------

#ifndef ARENA_initial_cap
# define ARENA_initial_cap 32
#endif

void ARENA_(init)(ARENA_name *ar) {
    ar->first = ar->last = NULL;
    ar->count = ar->capacity = 0;
}

void ARENA_(free)(ARENA_name *ar) {
    ARENA_region *ptr = ar->first, *aux;
    while(ptr != NULL) {
        aux = ptr->next;
        ARENA_(region_free)(ptr);
        ptr = aux;
    }
    ARENA_(init)(ar);
}

ARENA_type *ARENA_(new)(ARENA_name *ar) {
    // Verificamos se há memória suficiente para a nova alocação. Caso não
    // haja, alocamos uma nova região ao final da lista encadeada
    if(ar->last == NULL || ar->last->count + 1 > ar->last->capacity) {
        int cap = (ar->capacity == 0) ? ARENA_initial_cap
            : ar->capacity; // dobra a memória da arena
        ARENA_region *region = ARENA_(region_new)(cap);

        if(ar->last != NULL) {
            ar->last->next = region;
            region->prev = ar->last;
            ar->last = region;
        } else ar->first = ar->last = region;
        ar->capacity += cap;
    }
    // Alocamos o novo objeto ao fim da última região
    ARENA_type *ptr = &ar->last->contents[ar->last->count++];
# ifdef ARENA_elem_init
    ARENA_elem_init(ptr);
# endif
    ar->count += 1;
    return ptr;
}

void ARENA_(pop)(ARENA_name *ar, int n) {
    while(n > 0 && ar->last != NULL && ar->last->count >= n) {
        int d = ar->last->count - n; // d >= 0
        n -= ar->last->count; // n >= 0
        ar->last->count = d;
        // Se a última região está vazia, deve ser removida
        // Se n ainda for maior que 0, a checagem continua na anterior
        if(ar->last->count == 0) {
            ARENA_region *ptr = ar->last;
            ar->last = ar->last->prev;
            if(ar->last != NULL)
                ar->last->next = NULL;
            free_mem(ptr);
        }
    }
}

// -----------------------------------------------------------------------------

ARENA_iter ARENA_(iter_begin)(const ARENA_name *ar) {
    return (ARENA_iter){ .ptr = ar->first, .i = 0 };
}

ARENA_type *ARENA_(iter_next)(ARENA_iter *iter) {
    if(iter->ptr == NULL) return NULL;
    ARENA_region *region = iter->ptr;
    ARENA_type *res = &region->contents[iter->i];
    // Avanço da iteração
    iter->i += 1;
    if(iter->i >= region->count) {
        iter->i = 0;
        iter->ptr = region->next;
    }
    return res;
}

bool ARENA_(iter_end)(const ARENA_iter *iter) {
    return iter->ptr == NULL;
}

#endif // implementação

// -----------------------------------------------------------------------------

#endif // constantes obrigatórias
#undef ARENA_impl
#undef ARENA_decl
#undef ARENA_name
#undef ARENA_type
#undef ARENA_iter
#undef ARENA_region
#undef ARENA_initial_cap
#undef ARENA_elem_init
#undef ARENA_elem_free
#undef ARENA_
