#include <stdio.h>

#include "unicode.h"
#include "diagnostics.h"
#include "diags/lexical.h"
#include "memory/utils.h"

// Erro de codificação UTF-8 ---------------------------------------------------

Diagnostic *diag_bad_utf8(Loc loc, utf8_err error_code) {
    BadUtf8 *d = get_new(BadUtf8);
    diagnostic_init(&d->diag, loc, SEV_error, DIAG_bad_utf8);
    d->error_code = error_code;
    return (Diagnostic *) d;
}

void diag_bad_utf8_print(const DiagContext *ctx, const Diagnostic *d) {
    BadUtf8 *u = (BadUtf8 *) d;
    fprintf(ctx->log, "codificação utf-8 inválida (%s)",
            unicode_error_msg(u->error_code));
}

// Caractere não reconhecido ---------------------------------------------------

Diagnostic *diag_unrecognized(Loc loc, ch32 u) {
    Unrecognized *d = get_new(Unrecognized);
    diagnostic_init(&d->diag, loc, SEV_error, DIAG_unrecognized);
    d->unrecog = u;
    return (Diagnostic *) d;
}

void diag_unrecognized_print(const DiagContext *ctx, const Diagnostic *d) {
    Unrecognized *u = (Unrecognized *) d;
    char enc[5];
    unicode_encode_utf8(u->unrecog, enc);
    fprintf(ctx->log, "caractere não reconhecido '%s'", enc);
}

// Sequência de escape inválida ------------------------------------------------

Diagnostic *diag_invalid_escape(Loc loc, ch32 escape_ch) {
    InvalidEscape *d = get_new(InvalidEscape);
    diagnostic_init(&d->diag, loc, SEV_warning, DIAG_invalid_escape);
    d->escape_ch = escape_ch;
    return (Diagnostic *) d;
}

void diag_invalid_escape_print(const DiagContext *ctx, const Diagnostic *d) {
    InvalidEscape *u = (InvalidEscape *) d;
    char enc[5];
    unicode_encode_utf8(u->escape_ch, enc);
    fprintf(ctx->log, "sequência de escape '\\%s' é inválida", enc);
}
