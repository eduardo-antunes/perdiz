#include "tokens.h"
#include "ast.h"

// Enumerações em C/C++ são muito úteis, mas difíceis de depurar sem recorrer a
// uma ferramenta como o GDB. Isso porque elas são representadas como inteiros
// em tempo de execução, sem representações textuais - a não ser, é claro, que
// nós programadores façamos o trabalho sujo de providenciá-las nós mesmos.
//
// As representações textuais definidas abaixo são usadas principalmente para
// exibir a saída de cada um dos componentes do compilador de forma claramente
// legível. Isso permite uma depuração muito mais eficiente do que seria
// possível usando apenas o GDB (muito embora ele ainda seja muito útil), pois
// fornece ao desenvolvedor uma visão muito mais imediata de quaisquer erros
// cometidos em um desses componentes.

// Representações textuais dos tokens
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

// Representações textuais dos operadores unários na AST
const char *const unary_text [NUM_UNOPS] {
    "não"   ,
    "menos" ,
};

// Representações textuais dos operadores na AST
const char *const operator_text [NUM_OPERATORS] = {
    "subtração"       ,
    "adição"          ,
    "produto"         ,
    "divisão"         ,
    "divisão-inteira" ,
    "menor-que"       ,
    "maior-que"       ,
    "menor-igual"     ,
    "maior-igual"     ,
    "igual"           ,
    "diferente"       ,
    "disjunção"       ,
    "conjunção"       ,
};
