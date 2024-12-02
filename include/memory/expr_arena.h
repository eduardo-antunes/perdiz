#pragma once

#include <stddef.h>

// Alocador de memória estilo arena para a alocação de nós de expressão na AST.
// Em suma, a arena é uma lista encadeada de regiões, onde cada região é um
// vetor alocado de expressões

typedef struct expr_reg ExprRegion;
typedef struct expr Expr;

typedef struct {
    ExprRegion *first, *last;
    size_t total_capacity;
    size_t num_regions;
} ExprArena;

void expr_arena_init(ExprArena *a);

// Desaloca, em uma tacada só, todos os nós de expressão alocados com essa
// arena. Isso não é só tem uma excelente eficiência como também é muito
// prático, evitando bugs de desalocação e vazamentos
void expr_arena_free(ExprArena *a);

// Aloca um novo nó de expressão
Expr *expr_arena_get_new(ExprArena *a);
