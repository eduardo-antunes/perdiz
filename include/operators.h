#pragma once

// Definições relacionadas aos operadores, tanto unários quanto binários. Isso
// inclui alguns elementos de semântica, pelo simples fato de que não havia um
// lugar melhor para colocar isso

// Operadores unários
typedef enum : int {
    UNOP_mais = 0, // +
    UNOP_menos,    // -
    UNOP_negacao,  // não
    NUM_UNOP,
} UnOp;

// Representações textuais dos operadores unários
extern const char *unop_text [NUM_UNOP];

// Operadores binários
typedef enum : int {
    BINOP_sum = 0,    // +
    BINOP_sub,        // -
    BINOP_mul,        // *
    BINOP_exp,        // ^
    BINOP_div,        // '/'
    BINOP_idiv,       // '//'
    BINOP_mod,        // %
    BINOP_less,       // <
    BINOP_less_eq,    // <=
    BINOP_greater,    // >
    BINOP_greater_eq, // >=
    BINOP_eq,         // ==
    BINOP_ne,         // !=
    BINOP_disj,       // ou
    BINOP_conj,       // e
    NUM_BINOP,
} BinOp;

// Representações textuais dos operadores binários
extern const char *binop_text [NUM_BINOP];

// Classes de operadores, do ponto de vista da verificação de tipos. Nos
// comentários, elementos representativos de cada classe, para dar uma ideia
// da natureza de cada uma
typedef enum : int {
    OP_num = 0,    // +
    OP_num_real,   // divisão
    OP_num_inteiro,// divisão inteira
    OP_inteiro,    // %
    OP_logico,     // ou
    OP_relacional, // <
    OP_eq,         // ==
} OperatorClass;

// Mapeamento de operadores unários para classes
extern OperatorClass unop_class [NUM_BINOP];

// Mapeamento de operadores binários para classes
extern OperatorClass binop_class [NUM_BINOP];
