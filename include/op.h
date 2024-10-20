#ifndef RASCUNHO_OP_H
#define RASCUNHO_OP_H

#include <utility>
#include "tokens.h"
#include "tipos.h"

// Operadores unários na linguagem rascunho
enum UnaryOp {
    UNOP_NEG,   // 'não'
    UNOP_MINUS, // '-'
    NUM_UNOPS,
};

// Representações textuais dos operadores unários
extern const char *const unary_text [NUM_UNOPS];

// Operadores (binários) na linguagem rascunho
enum Operator {
    OP_SUB = 0,    // '-'
    OP_ADD,        // '+'
    OP_MUL,        // '*'
    OP_DIV,        // '/'
    OP_IDIV,       // '//'
    OP_MOD,        // '%'
    OP_LESS,       // '<'
    OP_GREATER,    // '>'
    OP_LESS_EQ,    // '<='
    OP_GREATER_EQ, // '>='
    OP_EQUAL,      // '=='
    OP_NOT_EQUAL,  // '!='
    OP_DISJ,       // 'ou'
    OP_CONJ,       // 'e'
    NUM_OPS,
};

// Representações textuais dos operadores, definidas no arquivo src/data.cpp.
// Ao modificar a enumeração acima, seja responsável e atualize esse vetor também
extern const char *const operator_text [NUM_OPS];

// Fornece um par (operador, precedência) correspondente ao token dado. Se o
// token não puder ser um operador, retorna (-1, -1)
std::pair<Operator, int> binop(Token_t tok);

// Fornece um par (tipo_esperado, tipo_resultado) correspondente ao operador dado
std::pair<Tipo, Tipo> binop_tipos(Operator op);

#endif // RASCUNHO_OP_H
