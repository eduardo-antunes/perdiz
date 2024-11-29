#pragma once

#include "utils/strings.h"
#include <stdint.h>
#include <stdbool.h>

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

// Operadores unários
typedef enum {
    UNOP_menos = 0, // -
    UNOP_negacao,   // não
    NUM_UNOP,
} UnOp;

// Operadores binários
typedef enum {
    // Aritmética
    BINOP_soma = 0,       // +
    BINOP_subtrai,        // -
    BINOP_multiplica,     // *
    BINOP_divide,         // '/'
    BINOP_divide_inteiro, // '//'

    // Relacionais
    BINOP_menor,       // <
    BINOP_maior,       // >
    BINOP_igual,       // ==
    BINOP_menor_igual, // <=
    BINOP_maior_igual, // >=
    BINOP_diferente,   // !=

    // Lógicos
    BINOP_disj, // ou
    BINOP_conj, // e
    NUM_BINOP,
} BinOp;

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

// Aloca e inicializa uma expressão qualquer
Expr *expr_new(TipoExpr tipo);

// Desaloca toda a memória alocada para uma expressão
void expr_free(Expr *expr);
