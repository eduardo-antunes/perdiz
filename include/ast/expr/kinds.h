#pragma once

// Define representações concretas para alguns tipos específicos de expressões

#include <stddef.h>
#include "operators.h"
typedef struct expr Expr;

// Expressão literal de vetor
typedef struct {
    Expr **items;
    size_t num_items;
} ExprVetor;

typedef struct {
    Expr *rhs;
    UnOp op;
} ExprUnaria;

typedef struct {
    Expr *lhs, *rhs;
    BinOp op;
} ExprBinaria;
