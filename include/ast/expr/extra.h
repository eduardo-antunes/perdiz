#pragma once

// Define estruturas para tipos mais elaborados de expressão

#include <stddef.h>
typedef struct expr Expr; // definido em core.h

// Expressão literal de vetor
typedef struct {
    Expr **items;
    size_t num_items;
} ExprVetor;

// Operadores unários
typedef enum {
    UNOP_mais,    // +
    UNOP_menos,   // -
    UNOP_negacao, // não
    NUM_UNOP,
} UnOp;

typedef struct {
    Expr *rhs;
    UnOp op;
} ExprUnaria;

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

typedef struct {
    Expr *lhs, *rhs;
    BinOp op;
} ExprBinaria;
