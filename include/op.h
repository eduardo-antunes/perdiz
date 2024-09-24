#ifndef RASCUNHO_OP_H
#define RASCUNHO_OP_H

#include <utility>
#include "tokens.h"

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
#define BAD_OP static_cast<Operator>(-1)

// Representações textuais dos operadores, definidas no arquivo src/enums.cpp.
// Ao modificar a enumeração acima, seja responsável e atualize esse vetor também
extern const char *const operator_text [NUM_OPS];

// Categorias de operadores binários. Útil para verificação de tipos
enum OperatorKind {
    KIND_ARIT,  // '+', '-', '*'
    KIND_REL,   // '<', '>', '<=', '>=', '==', '!='
    KIND_LOGIC, // 'e', 'ou'
    KIND_DIV,   // '/', '//'
};
#define BAD_KIND static_cast<OperatorKind>(-1)

// Fornece um par (operador, precedência) correspondente ao token dado. Se o
// token não puder ser um operador, retorna (BAD_OP, -1)
std::pair<Operator, int> binop(Token tok);

// Fornece a categoria para o operador dado
OperatorKind kind_of(Operator op);

#endif // RASCUNHO_OP_H
