#pragma once

// Define estruturas para tipos mais elaborados de expressão

#include <stddef.h>
#include "ast/expr/operators.h"
typedef struct expr Expr; // definido em core.h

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
