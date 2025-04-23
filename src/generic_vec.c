#include <stddef.h>

#include "memory.h"
#include "generic_vec.h"

void generic_vec_init(GenericVec *vec) {
    vec->contents = NULL;
    vec->count = vec->capacity = 0;
}

void generic_vec_free(GenericVec *vec) {
    free_mem(vec->contents);
    generic_vec_init(vec);
}

#define VEC_INITIAL_CAP   16
#define VEC_GROWTH_FACTOR 2

void generic_vec_push(GenericVec *vec, void *ptr) {
    if(vec->count + 1 > vec->capacity) {
        size_t cap = (vec->capacity == 0) ?
            VEC_INITIAL_CAP : vec->capacity * VEC_GROWTH_FACTOR;
        vec->contents = reallocate(vec->contents, cap, sizeof(void*));
        vec->capacity = cap;
    }
    vec->contents[vec->count++] = ptr;
}

#undef VEC_INITIAL_CAP
#undef VEC_GROWTH_FACTOR

void generic_vec_set(GenericVec *vec, size_t i, void *ptr) {
    if(vec->capacity <= i) generic_vec_resize(vec, i + 1);
    if(vec->count <= i) vec->count = i + 1;
    vec->contents[i] = ptr;
}

void generic_vec_resize(GenericVec *vec, size_t capacity) {
    vec->contents = reallocate(vec->contents, capacity, sizeof(void*));
    for(size_t i = vec->capacity; i < capacity; ++i)
        vec->contents[i] = NULL;
    vec->capacity = capacity;
}

// -----------------------------------------------------------------------------

typedef struct vec_region {
    struct vec_region *next;
    size_t count, capacity;
    GenericVec contents[];
} VecRegion;

static VecRegion *vec_region_new(size_t capacity) {
    VecRegion *r = reallocate(NULL, 1, sizeof(VecRegion)
            + capacity * sizeof(GenericVec));
    r->next = NULL;
    r->count = 0;
    r->capacity = capacity;
    return r;
}

static void vec_region_free(VecRegion *r) {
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
        vec_region_free(ptr);
        ptr = aux;
    }
    vec_arena_init(a);
}

#define VEC_ARENA_INITIAL_CAP   16
#define VEC_ARENA_GROWTH_FACTOR 2

GenericVec *vec_arena_new(VecArena *a) {
    // Verificamos se há memória suficiente para a nova alocação. Caso não
    // haja, alocamos uma nova região ao final da lista encadeada
    if(a->last == NULL || a->last->count + 1 > a->last->capacity) {
        size_t new_cap = (a->total_capacity == 0) ? VEC_ARENA_INITIAL_CAP
            : (VEC_ARENA_GROWTH_FACTOR - 1) * a->total_capacity;
        VecRegion *r = vec_region_new(new_cap);

        if(a->last != NULL) {
            a->last->next = r;
            a->last = r;
        } else a->first = a->last = r;
        a->total_capacity += new_cap;
    }
    // Alocamos o novo vetor genérico do final da última região
    GenericVec *vec = &a->last->contents[a->last->count++];
    generic_vec_init(vec);
    return vec;
}

#undef VEC_ARENA_INITIAL_CAP
#undef VEC_ARENA_GROWTH_FACTOR
