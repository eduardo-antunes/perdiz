#pragma once

// Alocador de memória estilo arena para a alocação de nós de expressão na AST.
// Em suma, a arena é uma lista encadeada de regiões, onde cada região é um
// vetor alocado de expressões

#include <stddef.h>
#include "utils/arena.h"

typedef struct expr_reg ExprRegion;
typedef struct expr Expr;

typedef struct expr_arena {
    VecArena *vecs; // injeção externa
    ExprRegion *first, *last;
    size_t total_capacity;
} ExprArena;

void expr_arena_init(ExprArena *a, VecArena *vecs);

void expr_arena_free(ExprArena *a);

// Aloca um novo nó de expressão
Expr *expr_arena_new(ExprArena *a);

// Aloca um vetor de ponteiros, a ser usado para referenciar n expressões a
// partir de um nó específico (i.e. em literais vetoriais)
GenericVec *expr_arena_new_vec(ExprArena *a);
