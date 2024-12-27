#include <stddef.h>

#include "memory.h"
#include "utils/arena.h"

#include "ast/expr/core.h"
#include "ast/expr/arena.h"

typedef struct expr_reg {
    struct expr_reg *next;
    size_t count, capacity;
    Expr contents[]; // membro vetorial flexível (evita alocações extras)
} ExprRegion;

// Aloca uma nova região vazia com a capacidade especificada
static ExprRegion *region_new(size_t capacity) {
    ExprRegion *r = reallocate(NULL, 1, sizeof(ExprRegion)
            + capacity * sizeof(Expr)); // alocação do vetor de conteúdos
    r->next = NULL;
    r->count = 0;
    r->capacity = capacity;
    return r;
}

// Desaloca uma região
static void region_free(ExprRegion *r) {
    free_mem(r);
}

// -----------------------------------------------------------------------------

void expr_arena_init(ExprArena *a, VecArena *vecs) {
    a->vecs = vecs;
    a->first = a->last = NULL;
    a->total_capacity = 0;
}

void expr_arena_free(ExprArena *a) {
    // Percorremos a lista encadeada desalocando cada região
    ExprRegion *ptr = a->first, *aux;
    while(ptr != NULL) {
        aux = ptr->next;
        region_free(ptr);
        ptr = aux;
    }
    expr_arena_init(a, NULL);
}

#define INITIAL_CAP   32
#define GROWTH_FACTOR 2

Expr *expr_arena_new(ExprArena *a) {
    if(a->last == NULL || a->last->count + 1 > a->last->capacity) {
        // Se não há espaço livre na última região, a arena precisa de mais
        // espaço. Alocamos uma nova região para aumentar a capacidade
        size_t cap = (a->total_capacity == 0) ? INITIAL_CAP
            : (GROWTH_FACTOR - 1) * a->total_capacity;
        ExprRegion *region = region_new(cap);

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

GenericVec *expr_arena_new_vec(ExprArena *a) {
    return vec_arena_new(a->vecs);
}
