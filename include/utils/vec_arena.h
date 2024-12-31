#pragma once

// Arena de vetores genéricos

#include <stddef.h>

typedef struct vec GenericVec;
typedef struct vec_reg VecRegion;

typedef struct {
    VecRegion *first, *last;
    size_t total_capacity;
} VecArena;

void vec_arena_init(VecArena *a);

void vec_arena_free(VecArena *a);

// Aloca um novo vetor genérico, vazio e inicializado
GenericVec *vec_arena_new(VecArena *a);
