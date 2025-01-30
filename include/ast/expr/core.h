#pragma once

// Define a forma de representação utilizada para expressões na AST

#include <stdint.h>
#include <stdbool.h>

#include "utils/vec.h"
#include "strings/view.h"

#include "unicode.h"
#include "operators.h"

#define LIST_OF_EXPRS \
    X(inteiro)        \
    X(real)           \
    X(logico)         \
    X(carac)          \
    X(texto)          \
    X(ref)            \
    X(vetor)          \
    X(unaria)         \
    X(binaria)

typedef enum {
# define X(name) EXPR_##name,
    LIST_OF_EXPRS
# undef X
    NUM_EXPR,
} TipoExpr;

typedef struct {
    struct expr *rhs;
    UnOp op;
} ExprUnaria;

typedef struct {
    struct expr *lhs, *rhs;
    BinOp op;
} ExprBinaria;

typedef struct expr {
    union {
        int64_t inteiro;
        double real;
        bool logico;
        ch32 carac;
        StringView texto; // string internalizada
        struct lval *ref; // referência a um espaço de memória

        GenericVec *vetor; // ponteiros para expressões
        ExprUnaria unaria;
        ExprBinaria binaria;
    } as;
    TipoExpr tipo; // etiqueta de tipo
} Expr;
