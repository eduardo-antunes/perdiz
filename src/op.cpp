#include <utility>
#include "tokens.h"
#include "op.h"

// Fornece um par (operador, precedência) correspondente ao token dado. Se o
// token não puder ser um operador, retorna (BAD_OP, -1)
std::pair<Operator, int> binop(Token tok) {
# define B(tok, op, prec) case tok: return {op, prec}
    switch(tok) {
        /*  TOKEN            OPERADOR        PRECEDÊNCIA */
        B ( TOK_DISJ       , OP_DISJ       ,           0 );
        B ( TOK_CONJ       , OP_CONJ       ,           1 );
        B ( TOK_EQUAL_EQ   , OP_EQUAL      ,           2 );
        B ( TOK_BANG_EQ    , OP_NOT_EQUAL  ,           2 );
        B ( TOK_LESS       , OP_LESS       ,           3 );
        B ( TOK_LESS_EQ    , OP_LESS_EQ    ,           3 );
        B ( TOK_GREATER    , OP_GREATER    ,           3 );
        B ( TOK_GREATER_EQ , OP_GREATER_EQ ,           3 );
        B ( TOK_PLUS       , OP_ADD        ,           4 );
        B ( TOK_MINUS      , OP_SUB        ,           4 );
        B ( TOK_STAR       , OP_MUL        ,           5 );
        B ( TOK_SLASH      , OP_DIV        ,           5 );
        B ( TOK_DSLASH     , OP_IDIV       ,           5 );
        default: return { BAD_OP, -1 }; // inválido
    }
# undef B
}

// Fornece a categoria para o operador dado
OperatorKind kind_of(Operator op) {
    switch(op) {
        case OP_SUB:
        case OP_ADD:
        case OP_MUL:
            return KIND_ARIT;

        case OP_DIV:
        case OP_IDIV:
            return KIND_DIV;

        case OP_LESS:
        case OP_GREATER:
        case OP_LESS_EQ:
        case OP_GREATER_EQ:
        case OP_EQUAL:
        case OP_NOT_EQUAL:
            return KIND_REL;

        case OP_DISJ:
        case OP_CONJ:
            return KIND_LOGIC;

        default: return BAD_KIND;
    }
}
