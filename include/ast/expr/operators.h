#pragma once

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
