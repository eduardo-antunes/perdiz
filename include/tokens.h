#ifndef RASCUNHO_TOKENS_H
#define RASCUNHO_TOKENS_H

#include "diagnostics/loc.h"

// Tipos de tokens reconhecidos na linguagem rascunho
enum Token_t {
    TOK_END = 0,      // final do código-fonte
    TOK_INTEIRO,      // números inteiros
    TOK_REAL,         // números reais
    TOK_LOGICO,       // valores lógicos (verdadeiro e falso)
    TOK_TEXTO,        // strings literais
    TOK_IDENT,        // identificadores
    TOK_CONST,        // identificadores de constantes
    TOK_TIPO,         // identificadores de tipo (temporário)

    TOK_OPEN_PAREN,   // '('
    TOK_CLOSE_PAREN,  // '('
    TOK_OPEN_SQUARE,  // '['
    TOK_CLOSE_SQUARE, // ']'
    TOK_OPEN_CURLY,   // '{'
    TOK_CLOSE_CURLY,  // '}'
    TOK_SEMI,         // ';'
    TOK_COMMA,        // ','

    TOK_PLUS,         // '+'
    TOK_MINUS,        // '-'
    TOK_STAR,         // '*'
    TOK_SLASH,        // '/'
    TOK_DSLASH,       // '//'
    TOK_PERCENT,      // '%'
    TOK_LESS,         // '<'
    TOK_GREATER,      // '>'
    TOK_EQUAL,        // '='
    TOK_LESS_EQ,      // '<='
    TOK_GREATER_EQ,   // '>='
    TOK_EQUAL_EQ,     // '=='
    TOK_BANG_EQ,      // '!='
    TOK_CONJ,         // 'e'
    TOK_NEG,          // 'não'
    TOK_DISJ,         // 'ou'

    TOK_SE,           // 'se'
    TOK_SEJA,         // 'seja'
    TOK_SENAO,        // 'senão'
    TOK_ESCOLHA,      // 'escolha'
    TOK_CASO,         // 'caso'
    TOK_PADRAO,       // 'padrão'
    TOK_ENQUANTO,     // 'enquanto'
    TOK_ESTRUTURA,    // 'estrutura'
    TOK_PARA,         // 'para'
    TOK_CADA,         // 'cada'
    TOK_DE,           // 'de'
    TOK_ATE,          // 'até'
    TOK_PASSO,        // 'passo'

    TOK_ERROR,        // sinaliza a ocorrência de um erro léxico
    NUM_TOKENS,
};

// Representações textuais dos tipos de tokens, definidas no arquivo src/enums.cpp,
// para fins de depuração apenas
extern const char *const token_debug_text [NUM_TOKENS];

// Representações textuais dos tipos de tokens para fins de mensagens de erro.
// Definidas em src/enums.cpp
extern const char *const token_text [NUM_TOKENS];

// Um token é definido por seu tipo e sua localização
struct Token {
    Token_t tipo;
    Loc loc;
};

#endif // RASCUNHO_TOKENS_H
