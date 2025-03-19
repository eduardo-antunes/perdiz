#include <stdio.h>

#include "unicode.h"
#include "tipos/core.h"
#include "strings/view.h"

#include "diagnostics/core.h"
#include "diagnostics/kinds.h"
#include "diagnostics/pretty_print.h"

void diag_message_print(const Diagnostic *diag) {
    eprintf("%s", diag->as.message);
}

void diag_message_s_print(const Diagnostic *diag) {
    eprintf("%s", diag->as.message_s.message);
}

void diag_message_s_suggest(const Diagnostic *diag) {
    eprintf("%s", diag->as.message_s.suggestion);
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

// -----------------------------------------------------------------------------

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
    print_token(diag->as.unexpected_tok.expected);
}

void diag_unexpected_tok_var_print(const Diagnostic *diag) {
    eprintf("não esperava encontrar ");
    print_token(diag->as.unexpected_tok_var.obtained);
    eprintf(" nessa posição");
}

void diag_unexpected_tok_var_suggest(const Diagnostic *diag) {
    eprintf("Em vez disso, esperava ");
    for(size_t i = 0; i < diag->as.unexpected_tok_var.num_expected; ++i) {
        if(i != 0) {
            if(i == diag->as.unexpected_tok_var.num_expected - 1)
                eprintf(" ou "); // último na lista
            else eprintf(", ");
        }
        print_token(diag->as.unexpected_tok_var.expected[i]);
    }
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

// -----------------------------------------------------------------------------

void diag_unexpected_type_print(const Diagnostic *diag) {
    eprintf("não esperava encontrar um valor do tipo ");
    tipo_fprint(stderr, diag->as.unexpected_type.obtained);
}


void diag_unexpected_type_suggest(const Diagnostic *diag) {
    eprintf("Em vez disso, esperava valor do tipo ");
    tipo_fprint(stderr, diag->as.unexpected_type.expected);
}

void diag_unexpected_type_msg_print(const Diagnostic *diag) {
    eprintf("não esperava encontrar um valor do tipo ");
    tipo_fprint(stderr, diag->as.unexpected_type_msg.obtained);
}

void diag_unexpected_type_msg_suggest(const Diagnostic *diag) {
    eprintf("%s", diag->as.unexpected_type_msg.message);
}

void diag_unexpected_type_sim_print(const Diagnostic *diag) {
    eprintf("não esperava encontrar um valor do tipo ");
    tipo_fprint(stderr, diag->as.unexpected_type_sim.obtained);
}


void diag_unexpected_type_sim_suggest(const Diagnostic *diag) {
    const char *text = tipo_simples_text[diag->as.unexpected_type_sim.expected];
    eprintf("Em vez disso, esperava valor do tipo %s", text);
}

void diag_unexpected_type_num_print(const Diagnostic *diag) {
    eprintf("não esperava encontrar um valor do tipo ");
    tipo_fprint(stderr, diag->as.unexpected_type_num);
}


void diag_unexpected_type_num_suggest(const Diagnostic *diag) {
    eprintf("Em vez disso, esperava valor do tipo real ou inteiro");
}

// -----------------------------------------------------------------------------

static inline const char *desc_sym(bool is_const) {
    return is_const ? "constante" : "variável";
}

void diag_undefined_ref_print(const Diagnostic *d) {
    const char *desc = desc_sym(d->as.sym_err.is_const);
    eprintf("%s '" STR_VIEW_FMT "' não está definida nesse ponto do código-fonte",
            desc, STR_VIEW_ARG(d->as.sym_err.name));
}

void diag_redeclaration_print(const Diagnostic *d) {
    const char *desc = desc_sym(d->as.sym_err.is_const);
    eprintf("redeclaração da %s '" STR_VIEW_FMT "'", desc,
            STR_VIEW_ARG(d->as.sym_err.name));
}

void diag_incorrect_arg_count_print(const Diagnostic *d) {
    eprintf("número incorreto de argumentos para a função " STR_VIEW_FMT,
            STR_VIEW_ARG(d->as.incorrect_arg_count.name));
}

void diag_incorrect_arg_count_suggest(const Diagnostic *d) {
    eprintf("Esperava %zu argumentos, obtive %zu",
            d->as.incorrect_arg_count.expected,
            d->as.incorrect_arg_count.obtained);
}
