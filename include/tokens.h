#ifndef RASCUNHO_TOKENS_H
#define RASCUNHO_TOKENS_H

// Tokens reconhecidos na linguagem rascunho
enum Token {
    TOK_END = 0,     // final do código-fonte
    TOK_INTEIRO,     // números inteiros
    TOK_REAL,        // números reais
    TOK_LOGICO,      // valores lógicos (verdadeiro e falso)
    TOK_TEXTO,       // strings literais
    TOK_IDENT,       // identificadores
    TOK_CONST,       // identificadores de constantes
    TOK_TIPO,        // identificadores de tipo (temporário)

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
    TOK_PERCENT,     // '%'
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
    TOK_CASO,        // 'caso'
    TOK_PADRAO,      // 'padrão'
    TOK_ENQUANTO,    // 'enquanto'
    TOK_ESTRUTURA,   // 'estrutura'

    TOK_ERR,              // erro léxico genérico
    TOK_ERR_TEXTO_ABERTO, // erro de string não terminada
    NUM_TOKENS,
};

// Testa se o token é um literal ou identificador
inline bool is_literal_token(Token tok) {
    return tok >= TOK_INTEIRO && tok <= TOK_CONST;
}

// Representações textuais dos tokens, definidas no arquivo src/enums.cpp. Ao
// modificar a enumeração acima,seja responsável e atualize esse vetor também
extern const char *const token_text [NUM_TOKENS];

// Representações textuais dos tokens para fins de mensagens de erro e não de
// depuração; portanto, as representações devem ser claras e intuitivas
extern const char *const token_user_text [NUM_TOKENS];

#endif // RASCUNHO_TOKENS_H
