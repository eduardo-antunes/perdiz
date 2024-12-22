#pragma once

#include <stdint.h>
#include <stdbool.h>

#include "symbols/core.h"
#include "strings/core.h"
#include "ast/expr/extra.h"

// Define a forma de representação utilizada para expressões na AST

#define LIST_OF_EXPRS \
    X(inteiro)        \
    X(real)           \
    X(logico)         \
    X(texto)          \
    X(sym)            \
    X(vetor)          \
    X(unaria)         \
    X(binaria)

// Tipos concretos de expressões
typedef enum {
# define X(name) EXPR_##name,
    LIST_OF_EXPRS
# undef X
    NUM_EXPR,
} TipoExpr;

typedef struct expr {
    union {
        int64_t inteiro;
        double real;
        bool logico;
        const StringView *texto; // string internalizada
        SymbolId sym;
        ExprVetor vetor;

        ExprUnaria unaria;
        ExprBinaria binaria;
    } as;
    TipoExpr tipo; // etiqueta de tipo
} Expr;
