#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "def/loc.h"
#include "utils/unicode.h"
#include "string/view.h"

// Tipos de tokens reconhecidos na linguagem
typedef enum {
    TOK_end = 0, // fim do código
    TOK_inteiro, // inteiros
    TOK_real,    // reais
    TOK_logico,  // verdadeiro ou falso
    TOK_texto,   // literais de texto
    TOK_carac,   // literais de caractere
    TOK_ident,   // identificadores
    TOK_const,   // constantes

    TOK_open_paren,   // (
    TOK_close_paren,  // (
    TOK_open_square,  // [
    TOK_close_square, // ]
    TOK_open_curly,   // {
    TOK_close_curly,  // }
    TOK_ampersand,    // &
    TOK_left_arrow,   // <-
    TOK_right_arrow,  // ->
    TOK_semi,         // ;
    TOK_comma,        // ,
    TOK_dot,          // .
    TOK_colon,        // :

    TOK_plus,       // +
    TOK_minus,      // -
    TOK_star,       // *
    TOK_slash,      // /
    TOK_dslash,     // //
    TOK_percent,    // %
    TOK_less,       // <
    TOK_greater,    // >
    TOK_equal,      // =
    TOK_less_eq,    // <=
    TOK_greater_eq, // >=
    TOK_equal_eq,   // ==
    TOK_bang_eq,    // !=
    TOK_conj,       // e
    TOK_neg,        // não
    TOK_disj,       // ou

    TOK_se,        // se
    TOK_seja,      // seja
    TOK_senao,     // senão
    TOK_escolha,   // escolha
    TOK_caso,      // caso
    TOK_padrao,    // padrão
    TOK_enquanto,  // enquanto
    TOK_estrutura, // estrutura
    TOK_para,      // para
    TOK_cada,      // cada
    TOK_de,        // de
    TOK_ate,       // até
    TOK_passo,     // passo
    TOK_reverso,   // reverso
    TOK_pare,      // pare
    TOK_continue,  // continue
    TOK_retorne,   // retorne
    TOK_funcao,    // função
    TOK_externa,   // externa

    TOK_tipo_inteiro, // 'inteiro'
    TOK_tipo_real,    // 'real'
    TOK_tipo_logico,  // 'lógico'
    TOK_tipo_texto,   // 'texto'
    TOK_tipo_carac,   // 'caractere'

    TOK_erro, // erro léxico ocorreu
    NUM_TOKENS,
} TipoToken;

// Representações textuais dos tipos de tokens, para mensagens de erro
extern const char *token_text [NUM_TOKENS];

// Tokens completos, que sabem onde estão no código
typedef struct {
    TipoToken tipo;
    Loc loc;
} Token;

// Valor auxiliar associado a um token
// Seu campo válido depende do tipo de token em questão
typedef union {
    int32_t inteiro;
    double real;
    bool logico;
    StringView texto;
    ch32 carac;
} TokValue;
