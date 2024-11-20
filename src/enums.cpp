#include "tipos.h"
#include "tokens.h"
#include "op.h"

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

// Representações textuais dos tokens para fins de depuração apenas
const char *const token_debug_text [NUM_TOKENS] = {
    "END"          ,
    "INTEIRO"      ,
    "REAL"         ,
    "LOGICO"       ,
    "TEXTO"        ,
    "IDENT"        ,
    "CONST"        ,
    "TIPO"         ,

    "OPEN_PAREN"   ,
    "CLOSE_PAREN"  ,
    "OPEN_SQUARE"  ,
    "CLOSE_SQUARE" ,
    "OPEN_CURLY"   ,
    "CLOSE_CURLY"  ,
    "SEMI"         ,
    "COMMA"        ,

    "PLUS"         ,
    "MINUS"        ,
    "STAR"         ,
    "SLASH"        ,
    "DSLASH"       ,
    "PERCENT"      ,
    "LESS"         ,
    "GREATER"      ,
    "EQUAL"        ,
    "LESS_EQ"      ,
    "GREATER_EQ"   ,
    "EQUAL_EQ"     ,
    "BANG_EQ"      ,
    "CONJ"         ,
    "NEG"          ,
    "DISJ"         ,

    "SE"           ,
    "SEJA"         ,
    "SENÃO"        ,
    "ESCOLHA"      ,
    "CASO"         ,
    "PADRÃO"       ,
    "ENQUANTO"     ,
    "ESTRUTURA"    ,
    "PARA"         ,
    "CADA"         ,
    "DE"           ,
    "ATÉ"          ,
    "PASSO"        ,
    "ERRO"         ,
};

// Representações textuais dos tokens para fins de mensagens de erro e não de
// depuração; portanto, as representações devem ser claras e intuitivas
extern const char *const token_text [NUM_TOKENS] = {
    "final do código-fonte" ,
    "inteiro"               ,
    "número real"           ,
    "valor lógico"          ,
    "texto"                 ,
    "identificador"         ,
    "constante"             ,
    "identificador de tipo" ,

    "'('"                   ,
    "')'"                   ,
    "'['"                   ,
    "']'"                   ,
    "'{'"                   ,
    "'}'"                   ,
    "';'"                   ,
    "','"                   ,

    "'+'"                   ,
    "'-'"                   ,
    "'*'"                   ,
    "'/'"                   ,
    "'//'"                  ,
    "'%'"                   ,
    "'<'"                   ,
    "'>'"                   ,
    "'='"                   ,
    "'<='"                  ,
    "'>='"                  ,
    "'=='"                  ,
    "'!='"                  ,
    "'e'"                   ,
    "'não'"                 ,
    "'ou'"                  ,

    "'se'"                  ,
    "'seja'"                ,
    "'senão'"               ,
    "'escolha'"             ,
    "'caso'"                ,
    "'padrão'"              ,
    "'enquanto'"            ,
    "'estrutura'"           ,
    "'para'"                ,
    "'cada'"                ,
    "'de'"                  ,
    "'até'"                 ,
    "'passo'"               ,
    "???"                   ,
};

// Representações textuais dos operadores unários na AST
const char *const unary_text [NUM_UNOPS] {
    "não"   ,
    "menos" ,
};

// Representações textuais dos operadores na AST
const char *const operator_text [NUM_OPS] = {
    "subtração"       ,
    "adição"          ,
    "produto"         ,
    "divisão"         ,
    "divisão-inteira" ,
    "módulo"          ,
    "menor-que"       ,
    "maior-que"       ,
    "menor-igual"     ,
    "maior-igual"     ,
    "igual"           ,
    "diferente"       ,
    "disjunção"       ,
    "conjunção"       ,
};

// Representações textuais dos tipos
const char *tipo_primitivo_text [NUM_TIPOS] = {
    "inteiro"    ,
    "real"       ,
    "lógico"     ,
    "caractere"  ,
    "texto"      ,
    "vazio"      ,
};
