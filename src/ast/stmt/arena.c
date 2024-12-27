#include <stddef.h>

#include "memory.h"
#include "ast/stmt/core.h"
#include "utils/arena.h"
#include "ast/stmt/arena.h"

typedef struct stmt_reg {
    struct stmt_reg *next;
    size_t count, capacity;
    Stmt contents[]; // membro vetorial flexível (evita alocações extras)
} StmtRegion;

// Aloca uma nova região vazia com a capacidade especificada
static StmtRegion *region_new(size_t capacity) {
    StmtRegion *r = reallocate(NULL, 1, sizeof(StmtRegion)
            + capacity * sizeof(Stmt)); // alocação do vetor de conteúdos
    r->next = NULL;
    r->count = 0;
    r->capacity = capacity;
    return r;
}

// Desaloca uma região
static void region_free(StmtRegion *r) {
    free_mem(r);
}

#define INITIAL_CAP   32
#define GROWTH_FACTOR 2

void stmt_arena_init(StmtArena *a, VecArena *vecs) {
    a->vecs = vecs;
    a->first = a->last = NULL;
    a->total_capacity = 0;
}

void stmt_arena_free(StmtArena *a) {
    // Percorremos a lista encadeada desalocando cada região
    StmtRegion *ptr = a->first, *aux;
    while(ptr != NULL) {
        aux = ptr->next;
        region_free(ptr);
        ptr = aux;
    }
    stmt_arena_init(a, NULL);
}

Stmt *stmt_arena_new(StmtArena *a) {
    if(a->last == NULL || a->last->count + 1 > a->last->capacity) {
        // Se não há espaço livre na última região, a arena precisa de mais
        // espaço. Alocamos uma nova região para aumentar a capacidade
        size_t cap = (a->total_capacity == 0) ? INITIAL_CAP
            : (GROWTH_FACTOR - 1) * a->total_capacity;
        StmtRegion *region = region_new(cap);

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

GenericVec *stmt_arena_new_vec(StmtArena *a) {
    return vec_arena_new(a->vecs);
}
