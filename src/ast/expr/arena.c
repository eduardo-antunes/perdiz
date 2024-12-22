#include <stddef.h>

#include "memory.h"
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

#define INITIAL_CAP       32
#define GROWTH_FACTOR     2

void expr_arena_init(ExprArena *a) {
    a->first = a->last = NULL;
    a->total_capacity = 0;

    a->ptr_count = a->ptr_capacity = 0;
    a->expr_pointers = NULL;
}

void expr_arena_free(ExprArena *a) {
    // Percorremos a lista encadeada desalocando cada região
    ExprRegion *ptr = a->first, *aux;
    while(ptr != NULL) {
        aux = ptr->next;
        region_free(ptr);
        ptr = aux;
    }
    free_mem(a->expr_pointers); // desaloca vetor de ponteiros
    expr_arena_init(a);
}

Expr *expr_arena_get_new(ExprArena *a) {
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

#define PTR_INITIAL_CAP   32
#define PTR_GROWTH_FACTOR 2

Expr **expr_arena_get_new_ptr(ExprArena *a) {
    if(a->ptr_count + 1 > a->ptr_capacity) {
        size_t cap = (a->ptr_capacity == 0) ?
            PTR_INITIAL_CAP : a->ptr_capacity * PTR_GROWTH_FACTOR;
        a->expr_pointers = reallocate(a->expr_pointers, cap, sizeof(Expr*));
        a->ptr_capacity = cap;
    }
    return &a->expr_pointers[a->ptr_count++];
}

#undef PTR_INITIAL_CAP
#undef PTR_GROWTH_FACTOR
