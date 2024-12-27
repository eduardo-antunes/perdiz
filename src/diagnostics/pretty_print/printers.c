#include <stdio.h>

#include "debug.h"
#include "diagnostics/init_utils.h"
#include "unicode.h"
#include "strings/core.h"
#include "tipos/core.h"

#include "diagnostics/core.h"
#include "diagnostics/extra.h"

#include "diagnostics/pretty_print/core.h"
#include "diagnostics/pretty_print/printers.h"

void diag_message_print(const Diagnostic *diag) {
    eprintf("%s", diag->as.message);
}

void diag_utf8_error_print(const Diagnostic *diag) {
    const char *msg = unicode_error_msg(diag->as.utf8_error);
    eprintf("codificação utf-8 inválida (erro: %s)", msg);
}

void diag_unrecognized_print(const Diagnostic *diag) {
    char enc[5];
    unicode_encode_utf8(diag->as.unrecognized, enc);
    eprintf("caractere não reconhecido '%s'", enc);
}

void diag_invalid_escape_print(const Diagnostic *diag) {
    char enc[5];
    unicode_encode_utf8(diag->as.unrecognized, enc);
    eprintf("sequência de escape '\\%s' é inválida", enc);
}

// Definidos em extra.h --------------------------------------------------------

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

void diag_unexpected_tok_print(const Diagnostic *diag) {
    eprintf("não esperava encontrar ");
    print_token(diag->as.unexpected_tok.obtained);
    eprintf(" nessa posição");
}

void diag_unexpected_tok_suggest(const Diagnostic *diag) {
    eprintf("Em vez disso, esperava ");
    for(size_t i = 0; i < diag->as.unexpected_tok.num_expected; ++i) {
        if(i != 0) {
            if(i == diag->as.unexpected_tok.num_expected - 1)
                eprintf(" ou "); // último na lista
            else eprintf(", ");
        }
        print_token(diag->as.unexpected_tok.expected[i]);
    }
}

void diag_unexpected_tok2_print(const Diagnostic *diag) {
    eprintf("não esperava encontrar ");
    print_token(diag->as.unexpected_tok2.obtained);
    eprintf(" nessa posição");
}

void diag_unexpected_tok2_suggest(const Diagnostic *diag) {
    eprintf("Em vez disso, esperava ");
    print_token(diag->as.unexpected_tok2.expected);
}

void diag_unexpected_tok_msg_print(const Diagnostic *diag) {
    eprintf("não esperava encontrar ");
    print_token(diag->as.unexpected_tok_msg.obtained);
    eprintf(" nessa posição");
}

void diag_unexpected_tok_msg_suggest(const Diagnostic *diag) {
    eprintf("Em vez disso, esperava %s",
            diag->as.unexpected_tok_msg.expected_msg);
}

void diag_undefined_ref_print(const Diagnostic *d) {
    const char *s = d->as.undefined_ref.is_const ? "constante" : "variável";
    eprintf("%s '" STR_VIEW_FMT "' não está definida nesse ponto do código-fonte",
            s, STR_VIEW_ARG(*d->as.undefined_ref.name));
}

void diag_unexpected_type_print(const Diagnostic *diag) {
    eprintf("não esperava encontrar um valor do tipo ");
    tipo_print(stderr, diag->as.unexpected_type.obtained);
}

void diag_unexpected_type_suggest(const Diagnostic *diag) {
    eprintf("Em vez disso, esperava valor do tipo ");
    for(size_t i = 0; i < diag->as.unexpected_type.num_expected; ++i) {
        if(i != 0) {
            if(i == diag->as.unexpected_type.num_expected - 1)
                eprintf(" ou "); // último na lista
            else eprintf(", ");
        }
        TipoSimples t = diag->as.unexpected_type.expected[i];
        eprintf("%s", tipo_simples_text[t]);
    }
}

void diag_unexpected_type2_print(const Diagnostic *diag) {
    eprintf("não esperava encontrar um valor do tipo ");
    tipo_print(stderr, diag->as.unexpected_type2.obtained);
}

void diag_unexpected_type2_suggest(const Diagnostic *diag) {
    eprintf("Em vez disso, esperava valor do tipo ");
    tipo_print(stderr, diag->as.unexpected_type2.expected);
}
