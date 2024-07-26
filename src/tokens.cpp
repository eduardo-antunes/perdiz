#include "tokens.h"

// Representações textuais dos tokens. Infelizmente o C++, assim como o C, não
// nos dá muitas opções boas para imprimir enumerações; essa tabela é o melhor
// que dá pra fazer sem vender a alma pro pré-processador
const char *const token_text [NUM_TOKENS] = {
    "END"        ,
    "INTEIRO"    ,
    "REAL"       ,
    "LOGICO"     ,
    "IDENT"      ,
    "CONST"      ,

    "OPEN_PAREN" ,
    "CLOSE_PAREN",
    "OPEN_CURLY" ,
    "CLOSE_CURLY",
    "SEMI"       ,

    "PLUS"       ,
    "MINUS"      ,
    "STAR"       ,
    "SLASH"      ,
    "DSLASH"     ,
    "LESS"       ,
    "GREATER"    ,
    "EQUAL"      ,
    "LESS_EQ"    ,
    "GREATER_EQ" ,
    "EQUAL_EQ"   ,
    "BANG_EQ"    ,
    "CONJ"       ,
    "NEG"        ,
    "DISJ"       ,

    "SE"         ,
    "SEJA"       ,
    "SENÃO"      ,
    "ESCOLHA"    ,
    "ENQUANTO"   ,
    "ESTRUTURA"  ,
    "???"        ,
};
