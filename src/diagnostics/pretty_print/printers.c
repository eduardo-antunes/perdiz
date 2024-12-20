#include <stdio.h>
#include "unicode.h"

#include "diagnostics/core.h"
#include "diagnostics/parse.h"

#include "diagnostics/pretty_print/core.h"
#include "diagnostics/pretty_print/printers.h"

void print_message(const Diagnostic *diag) {
    eprintf("%s", diag->as.message);
}

void print_utf8_error(const Diagnostic *diag) {
    const char *msg = unicode_error_msg(diag->as.utf8_error);
    eprintf("codificação utf-8 inválida (erro: %s)", msg);
}

void print_unrecognized(const Diagnostic *diag) {
    char enc[5];
    unicode_encode_utf8(diag->as.unrecognized, enc);
    eprintf("caractere não reconhecido '%s'", enc);
}

void print_invalid_escape(const Diagnostic *diag) {
    char enc[5];
    unicode_encode_utf8(diag->as.unrecognized, enc);
    eprintf("sequência de escape '\\%s' é inválida", enc);
}

// Definidos em parse.h --------------------------------------------------------

// Escolhe a maneira apropriada de imprimir um token por si só
static void print_token(TipoToken tok_tipo) {
    switch(tok_tipo) {
        case TOK_end:
            eprintf("%s", token_text[tok_tipo]);
            break;
        case TOK_inteiro:
        case TOK_real:
        case TOK_logico:
        case TOK_texto:
        case TOK_ident:
            eprintf("um %s", token_text[tok_tipo]);
            break;
        case TOK_const:
            eprintf("uma %s", token_text[tok_tipo]);
            break;
        default:
            eprintf("'%s'", token_text[tok_tipo]);
    }
}

void print_unexpected_tok(const Diagnostic *diag) {
    eprintf("não esperava encontrar ");
    print_token(diag->as.unexpected_tok.obtained);
    eprintf(" nessa posição");
}

void suggest_unexpected_tok(const Diagnostic *diag) {
    eprintf("Em vez disso, esperava ");
    for(size_t i = 0; i < diag->as.unexpected_tok.num_expected; ++i) {
        if(i == diag->as.unexpected_tok.num_expected - 1)
            // Última possibilidade esperada
            eprintf(" ou ");
        else if(i != 0) eprintf(", ");
        print_token(diag->as.unexpected_tok.expected[i]);
    }
}

void print_unexpected_tok_msg(const Diagnostic *diag) {
    eprintf("não esperava encontrar ");
    print_token(diag->as.unexpected_tok_msg.obtained);
    eprintf(" nessa posição");
}

void suggest_unexpected_tok_msg(const Diagnostic *diag) {
    eprintf("Em vez disso, esperava %s",
            diag->as.unexpected_tok_msg.expected_msg);
}
