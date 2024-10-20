#include <utility>
#include "tipos.h"
#include "tokens.h"
#include "op.h"

#define P(a, b, c) case a: return {b, c}

// Fornece um par (operador, precedência) correspondente ao token dado. Se o
// token não puder ser um operador, retorna (-1, -1)
std::pair<Operator, int> binop(Token_t tok) {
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
}

// Fornece um par (tipo_esperado, tipo_resultado) correspondente ao operador dado
std::pair<Tipo, Tipo> binop_tipos(Operator op) {
    switch(op) {
        /*  OPERADOR        ESPERADO        RESULTADO    */
        P ( OP_SUB        , TIPO_NUMERICO , TIPO_NUMERICO );
        P ( OP_ADD        , TIPO_NUMERICO , TIPO_NUMERICO );
        P ( OP_MUL        , TIPO_NUMERICO , TIPO_NUMERICO );
        P ( OP_DIV        , TIPO_NUMERICO , TIPO_REAL     );
        P ( OP_IDIV       , TIPO_NUMERICO , TIPO_INTEIRO  );
        P ( OP_MOD        , TIPO_INTEIRO  , TIPO_INTEIRO  );
        P ( OP_LESS       , TIPO_NUMERICO , TIPO_LOGICO   );
        P ( OP_GREATER    , TIPO_NUMERICO , TIPO_LOGICO   );
        P ( OP_LESS_EQ    , TIPO_NUMERICO , TIPO_LOGICO   );
        P ( OP_GREATER_EQ , TIPO_NUMERICO , TIPO_LOGICO   );
        P ( OP_EQUAL      , TIPO_NUMERICO , TIPO_LOGICO   );
        P ( OP_NOT_EQUAL  , TIPO_NUMERICO , TIPO_LOGICO   );
        P ( OP_DISJ       , TIPO_LOGICO   , TIPO_LOGICO   );
        P ( OP_CONJ       , TIPO_LOGICO   , TIPO_LOGICO   );
        default: return { TIPO_AUSENTE, TIPO_AUSENTE };
    }
}

#undef P
