#include <stddef.h>

#include "memory.h"
#include "utils/vec.h"
#include "utils/vec_arena.h"

typedef struct vec_reg {
    struct vec_reg *next;
    size_t count, capacity;
    GenericVec contents[];
} VecRegion;

// Aloca uma nova região vazia com capacidade definida
static VecRegion *region_new(size_t capacity) {
    VecRegion *r = reallocate(NULL, 1, sizeof(VecRegion)
            + capacity * sizeof(GenericVec));
    r->next = NULL;
    r->count = 0;
    r->capacity = capacity;
    return r;
}

static void region_free(VecRegion *r) {
    for(size_t i = 0; i < r->count; ++i)
        generic_vec_free(&r->contents[i]);
    free_mem(r);
}

// -----------------------------------------------------------------------------

void vec_arena_init(VecArena *a) {
    a->first = a->last = NULL;
    a->total_capacity = 0;
}

void vec_arena_free(VecArena *a) {
    VecRegion *ptr = a->first, *aux;
    while(ptr != NULL) {
        aux = ptr->next;
        region_free(ptr);
        ptr = aux;
    }
    vec_arena_init(a);
}

#define INITIAL_CAP   16
#define GROWTH_FACTOR 2

GenericVec *vec_arena_new(VecArena *a) {
    if(a->last == NULL || a->last->count + 1 > a->last->capacity) {
        // Se não há espaço livre na última região, a arena precisa de mais
        // espaço. Alocamos uma nova região para aumentar a capacidade
        size_t cap = (a->total_capacity == 0) ? INITIAL_CAP
            : (GROWTH_FACTOR - 1) * a->total_capacity;
        VecRegion *region = region_new(cap);

        // Adicionamos a nova região ao final da lista
        if(a->last == NULL) {
            a->first = a->last = region; // lista vazia
        } else {
            a->last->next = region;
            a->last = region;
        }
        a->total_capacity += cap; // capacidade total aumentou
    }
    // Retornamos um ponteiro para o último espaço livre, inicializado
    GenericVec *vec = &a->last->contents[a->last->count++];
    generic_vec_init(vec);
    return vec;
}

#undef INITIAL_CAP
#undef GROWTH_FACTOR
