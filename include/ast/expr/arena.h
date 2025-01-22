#pragma once

// Alocador de memória estilo arena para a alocação de nós de expressão na AST.
// Em suma, a arena é uma lista encadeada de regiões, onde cada região é um
// vetor alocado de expressões

#include <stddef.h>
typedef struct expr_reg ExprRegion;
typedef struct expr Expr;

typedef struct expr_arena {
    ExprRegion *first, *last;
    size_t total_capacity;
} ExprArena;

void expr_arena_init(ExprArena *a);

void expr_arena_free(ExprArena *a);

Expr *expr_arena_new(ExprArena *a);

void expr_arena_pop(ExprArena *a, size_t n);
