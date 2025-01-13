#pragma once

// Alocador estilo arena para alocação de L-values

#include <stddef.h>
typedef struct lval_reg LvalueRegion;
typedef struct lval Lvalue;

typedef struct lval_arena {
    LvalueRegion *first, *last;
    size_t total_capacity;
} LvalArena;

void lval_arena_init(LvalArena *a);

void lval_arena_free(LvalArena *a);

Lvalue *lval_arena_new(LvalArena *a);
