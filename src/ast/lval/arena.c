#include <stddef.h>

#include "memory.h"
#include "ast/lval/core.h"
#include "ast/lval/arena.h"

typedef struct lval_reg {
    struct lval_reg *next;
    size_t count, capacity;
    Lval contents[];
} lvalRegion;

// Aloca uma nova região vazia com a capacidade especificada
static lvalRegion *region_new(size_t capacity) {
    lvalRegion *r = reallocate(NULL, 1, sizeof(LvalueRegion)
            + capacity * sizeof(Lval)); // alocação do vetor de conteúdos
    r->next = NULL;
    r->count = 0;
    r->capacity = capacity;
    return r;
}

// Desaloca uma região
static void region_free(lvalRegion *r) {
    free_mem(r);
}

// -----------------------------------------------------------------------------

void lval_arena_init(LvalArena *a) {
    a->first = a->last = NULL;
    a->total_capacity = 0;
}

void lval_arena_free(LvalArena *a) {
    // Percorremos a lista encadeada desalocando cada região
    lvalRegion *ptr = a->first, *aux;
    while(ptr != NULL) {
        aux = ptr->next;
        region_free(ptr);
        ptr = aux;
    }
    lval_arena_init(a);
}

#define INITIAL_CAP   32
#define GROWTH_FACTOR 2

Lval *lval_arena_new(LvalArena *a) {
    if(a->last == NULL || a->last->count + 1 > a->last->capacity) {
        // Se não há espaço livre na última região, a arena precisa de mais
        // espaço. Alocamos uma nova região para aumentar a capacidade
        size_t cap = (a->total_capacity == 0) ? INITIAL_CAP
            : (GROWTH_FACTOR - 1) * a->total_capacity;
        lvalRegion *region = region_new(cap);

        // Adicionamos a nova região ao final da lista
        if(a->last == NULL) {
            a->first = a->last = region; // lista vazia
        } else {
            a->last->next = region;
            a->last = region;
        }
        a->total_capacity += cap; // capacidade total aumentou
    }
    // Retornamos um ponteiro para o último espaço livre
    return &a->last->contents[a->last->count++];
}

#undef INITIAL_CAP
#undef GROWTH_FACTOR
