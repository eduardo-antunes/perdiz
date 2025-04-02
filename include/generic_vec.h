#pragma once

// Define um vetor dinâmico de ponteiros genéricos. Usado principalmente na
// AST, onde certos nós precisam de um número arbitrário de filhos. Também
// define uma arena simples para tais vetores, para facilitar a gerência de
// memória

#include <stddef.h>

typedef struct vec {
    void **contents;
    size_t count, capacity;
} GenericVec;

void generic_vec_init(GenericVec *vec);

void generic_vec_free(GenericVec *vec);

void generic_vec_push(GenericVec *vec, void *ptr);

void generic_vec_set(GenericVec *vec, void *ptr, size_t n);

void generic_vec_resize(GenericVec *vec, size_t capacity);

typedef struct {
    struct vec_region *first, *last;
    size_t total_capacity;
} VecArena;

void vec_arena_init(VecArena *a);

void vec_arena_free(VecArena *a);

GenericVec *vec_arena_new(VecArena *a);
