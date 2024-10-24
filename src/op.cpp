#include "op.h"
#include "tipos.h"
#include <cassert>
using namespace tipo;

// Fornece um par (operador, precedência) correspondente ao token dado. Se o
// token não puder ser um operador, retorna (-1, -1)
std::pair<Operator, int> binop(Token_t tok) {
# define P(a, b, c) case a: return {b, c}
    switch(tok) {
        /*  TOKEN            OPERADOR        PRECEDÊNCIA */
        P ( TOK_DISJ       , OP_DISJ       ,           0 );
        P ( TOK_CONJ       , OP_CONJ       ,           1 );
        P ( TOK_EQUAL_EQ   , OP_EQUAL      ,           2 );
        P ( TOK_BANG_EQ    , OP_NOT_EQUAL  ,           2 );
        P ( TOK_LESS       , OP_LESS       ,           3 );
        P ( TOK_LESS_EQ    , OP_LESS_EQ    ,           3 );
        P ( TOK_GREATER    , OP_GREATER    ,           3 );
        P ( TOK_GREATER_EQ , OP_GREATER_EQ ,           3 );
        P ( TOK_PLUS       , OP_ADD        ,           4 );
        P ( TOK_MINUS      , OP_SUB        ,           4 );
        P ( TOK_STAR       , OP_MUL        ,           5 );
        P ( TOK_SLASH      , OP_DIV        ,           5 );
        P ( TOK_DSLASH     , OP_IDIV       ,           5 );
        P ( TOK_PERCENT    , OP_MOD        ,           5 );
        default: return { static_cast<Operator> (-1), -1 }; // inválido
    }
# undef P
}

// Associa cada operador binário à sua forma de verificação de tipos
Checking operator_check(Operator op) {
    if(op >= OP_SUB && op <= OP_GREATER_EQ)
        return CHECK_NUMERICO;

    if(op >= OP_EQUAL && op <= OP_NOT_EQUAL)
        return CHECK_EQUAL;

    if(op >= OP_DISJ && op <= OP_CONJ)
        return CHECK_LOGICO;

    assert("[?] Algo deu errado em operator_check");
    return CHECK_NUMERICO;
}

// Associa cada operador binário à sua forma de determinar o tipo de seu
// resultado a partir do tipo de seus operandos
Result operator_res(Operator op) {
    if(op >= OP_SUB && op <= OP_MUL)
        return RES_NUMERICO;

    if(op == OP_DIV) return RES_REAL;
    if(op == OP_IDIV) return RES_INTEIRO;

    else if(op >= OP_LESS && op <= OP_CONJ)
        return RES_LOGICO;

    assert("[?] Algo deu errado em operator_res");
    return RES_NUMERICO;
}
