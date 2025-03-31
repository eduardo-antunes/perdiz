#include <stdio.h>  // IWYU pragma: keep
#include <stddef.h>

#include "tipos.h"
#include "unicode.h"

#include "diag/core.h"
#include "diag/print.h"

void diag_message_print(const Diagnostic *d) {
    eprintf("%s", d->as.message);
}

void diag_message_s_print(const Diagnostic *d) {
    eprintf("%s", d->as.message_s.message);
}

void diag_utf8_error_print(const Diagnostic *d) {
    const char *msg = unicode_error_msg(d->as.utf8_error);
    eprintf("codificação utf-8 inválida (erro: %s)", msg);
}

void diag_unrecognized_print(const Diagnostic *d) {
    char enc[5];
    unicode_encode_utf8(d->as.unrecognized, enc);
    eprintf("caractere não reconhecido '%s'", enc);
}

void diag_invalid_escape_print(const Diagnostic *d) {
    char enc[5];
    unicode_encode_utf8(d->as.unrecognized, enc);
    eprintf("sequência de escape '\\%s' é inválida", enc);
}

// -----------------------------------------------------------------------------

void token_eprint(TipoToken tok) {
    switch(tok) {
        case TOK_inteiro:
        case TOK_real:
        case TOK_logico:
        case TOK_texto:
        case TOK_ident:
            eprintf("um %s", token_text[tok]);
            break;
        case TOK_const:
            eprintf("uma %s", token_text[tok]);
            break;
        case TOK_end:
            eprintf("%s", token_text[tok]);
            break;
        default:
            eprintf("'%s'", token_text[tok]);
    }
}

void diag_unexpected_tok_print(const Diagnostic *d) {
    eprintf("não esperava encontrar ");
    token_eprint(d->as.unexpected_tok.obtained);
    eprintf(" nessa posição");
}

void diag_unexpected_tok_var_print(const Diagnostic *d) {
    eprintf("não esperava encontrar ");
    token_eprint(d->as.unexpected_tok_var.obtained);
    eprintf(" nessa posição");
}

void diag_unexpected_tok_msg_print(const Diagnostic *d) {
    eprintf("não esperava encontrar ");
    token_eprint(d->as.unexpected_tok_msg.obtained);
    eprintf(" nessa posição");
}

// -----------------------------------------------------------------------------

void diag_undefined_ref_print(const Diagnostic *d) {
    eprintf("símbolo '" SV_FMT "'", SV_ARG(d->as.name_sym));
    eprintf("não está definido nesse ponto do código-fonte");
}

void diag_redeclaration_print(const Diagnostic *d) {
    eprintf("símbolo '" SV_FMT "'", SV_ARG(d->as.name_sym));
    eprintf("já havia sido declarado nesse escopo");
}

void diag_wrong_arg_count_print(const Diagnostic *d) {
    eprintf("número incorreto de argumentos para a função " SV_FMT,
            SV_ARG(d->as.wrong_arg_count.name));
}

void diag_unexpected_type_print(const Diagnostic *d) {
    eprintf("não esperava encontrar um valor do tipo ");
    tipo_print(stderr, d->as.unexpected_type.obtained);
}

void diag_unexpected_type_msg_print(const Diagnostic *d) {
    eprintf("não esperava encontrar um valor do tipo ");
    tipo_print(stderr, d->as.unexpected_type_msg.obtained);
}
