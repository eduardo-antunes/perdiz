#pragma once

#include <stdint.h>
#include <stdbool.h>

#include "strings/core.h"
#include "ast/expr/arena.h"
#include "ast/expr/operators.h"

// Define a forma de representação utilizada para expressões na AST

// Tipos concretos de expressões
typedef enum {
    EXPR_inteiro = 0,
    EXPR_real,
    EXPR_logico,
    EXPR_texto,
    EXPR_unaria,
    EXPR_binaria,

    NUM_EXPR,
} TipoExpr;

// Uma expressão é uma união etiquetada de seus variados tipos
typedef struct expr {
    union {
        // Literais
        int64_t inteiro;
        double real;
        bool logico;
        const StringView *texto; // string internalizada

        // Expressões unárias: <operador> <rhs>
        struct {
            struct expr *rhs;
            UnOp op;
        } unaria;

        // Expressões binárias: <lhs> <operador> <rhs>
        struct {
            struct expr *lhs, *rhs;
            BinOp op;
        } binaria;
    } as;

    TipoExpr tipo; // etiqueta de tipo
} Expr;
