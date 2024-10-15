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

// Representações textuais dos tokens
const char *const token_text [NUM_TOKENS] = {
    "END"        ,
    "INTEIRO"    ,
    "REAL"       ,
    "LOGICO"     ,
    "TEXTO"      ,
    "IDENT"      ,
    "CONST"      ,
    "TIPO"       ,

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
    "PERCENT"    ,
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
    "CASO"       ,
    "PADRÃO"     ,
    "ENQUANTO"   ,
    "ESTRUTURA"  ,
    "ERRO"       ,
    "ERRO_TEXTO" ,
};

// Representações textuais dos tokens para fins de mensagens de erro e não de
// depuração; portanto, as representações devem ser claras e intuitivas
extern const char *const token_user_text [NUM_TOKENS] = {
    "final do código-fonte"                 ,
    "um inteiro"                            ,
    "um número real"                        ,
    "um valor lógico (verdadeiro ou falso)" ,
    "um identificador"                      ,
    "uma constante"                         ,
    "um identificador de tipo"              ,

    "'('" ,
    "')'" ,
    "'{'" ,
    "'}'" ,
    "';'" ,

    "'+'"   ,
    "'-'"   ,
    "'*'"   ,
    "'/'"   ,
    "'//'"  ,
    "'<'"   ,
    "'>'"   ,
    "'='"   ,
    "'<='"  ,
    "'>='"  ,
    "'=='"  ,
    "'!='"  ,
    "'e'"   ,
    "'não'" ,
    "'ou'"  ,

    "a palavra-chave 'se'"        ,
    "a palavra-chave 'seja'"      ,
    "a palavra-chave 'senão'"     ,
    "a palavra-chave 'escolha'"   ,
    "a palavra-chave 'enquanto'"  ,
    "a palavra-chave 'estrutura'" ,
    "???",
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
const char *tipo_text(Tipo t) {
    switch(t) {
        case TIPO_AUSENTE:   return "<ausente>";
        case TIPO_INTEIRO:   return "inteiro";
        case TIPO_REAL:      return "real";
        case TIPO_NUMERICO:  return "inteiro";
        case TIPO_LOGICO:    return "lógico";
        case TIPO_CARACTERE: return "caractere";
        case TIPO_TEXTO:     return "texto";
    }
    return "???";
}
