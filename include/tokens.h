#ifndef RASCUNHO_TOKENS_H
#define RASCUNHO_TOKENS_H

// Tokens reconhecidos na linguagem rascunho
typedef enum {
    TOK_END = 0,     // final do código-fonte
    TOK_INTEIRO,     // números inteiros
    TOK_REAL,        // números reais
    TOK_LOGICO,      // valores lógicos (verdadeiro e falso)
    TOK_IDENT,       // identificadores
    TOK_CONST,       // identificadores de constantes

    TOK_OPEN_PAREN,  // '('
    TOK_CLOSE_PAREN, // '('
    TOK_OPEN_CURLY,  // '{'
    TOK_CLOSE_CURLY, // '}'
    TOK_SEMI,        // ';'

    TOK_PLUS,        // '+'
    TOK_MINUS,       // '-'
    TOK_STAR,        // '*'
    TOK_SLASH,       // '/'
    TOK_DSLASH,      // '//'
    TOK_LESS,        // '<'
    TOK_GREATER,     // '>'
    TOK_EQUAL,       // '='
    TOK_LESS_EQ,     // '<='
    TOK_GREATER_EQ,  // '>='
    TOK_EQUAL_EQ,    // '=='
    TOK_BANG_EQ,     // '!='
    TOK_CONJ,        // 'e'
    TOK_NEG,         // 'não'
    TOK_DISJ,        // 'ou'

    TOK_SE,          // 'se'
    TOK_SEJA,        // 'seja'
    TOK_SENAO,       // 'senão'
    TOK_ESCOLHA,     // 'escolha'
    TOK_ENQUANTO,    // 'enquanto'
    TOK_ESTRUTURA,   // 'estrutura'
    TOK_ERROR,       // erro léxico genérico
    NUM_TOKENS,
} Token;

// Representações textuais dos tokens, definidas no arquivo src/tokens.cpp. Ao
// modificar a enumeração acima,seja responsável e atualize esse vetor também
extern const char *const token_text [NUM_TOKENS];

#endif // RASCUNHO_TOKENS_H
