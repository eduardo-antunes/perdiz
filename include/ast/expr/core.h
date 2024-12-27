#pragma once

// Define a forma de representação utilizada para expressões na AST

#include <stdint.h>
#include <stdbool.h>

#include "utils/vec.h"
#include "symbols/core.h"
#include "strings/core.h"

#include "operators.h"

#define LIST_OF_EXPRS \
    X(inteiro)        \
    X(real)           \
    X(logico)         \
    X(texto)          \
    X(sym)            \
    X(vetor)          \
    X(unaria)         \
    X(binaria)

typedef enum {
# define X(name) EXPR_##name,
    LIST_OF_EXPRS
# undef X
    NUM_EXPR,
} TipoExpr;

typedef struct expr {
    union {
        uint64_t inteiro;
        double real;
        bool logico;
        const StringView *texto; // string internalizada
        SymbolId sym;
        GenericVec *vetor;

        struct {
            struct expr *rhs;
            UnOp op;
        } unaria;

        struct {
            struct expr *lhs, *rhs;
            BinOp op;
        } binaria;
    } as;
    TipoExpr tipo; // etiqueta de tipo
} Expr;
