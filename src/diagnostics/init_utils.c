#include <stddef.h>
#include "strings/view.h"
#include "utils.h"

#include "diagnostics/vec.h"
#include "diagnostics/core.h"
#include "diagnostics/kinds.h"
#include "diagnostics/init_utils.h"

// Inicializa os atributos básicos de um diagnóstico após adicioná-lo ao vetor
static Diagnostic *diag_push(DiagnosticVec *vec, Loc loc, Severity severity,
        TipoDiagnostic tipo) {
    Diagnostic *d = diagnostic_vec_push(vec);
    d->loc = loc;
    d->severity = severity;
    d->tipo = tipo;
    return d;
}

void diag_message(DiagnosticVec *vec, Loc loc, Severity sev,
        const char *message) {
    Diagnostic *d = diag_push(vec, loc, sev, DIAG_message);
    d->as.message = message;
}

void diag_message_s(DiagnosticVec *vec, Loc loc, Severity sev,
    const char *message, const char *suggestion) {
    Diagnostic *d = diag_push(vec, loc, sev, DIAG_message_s);
    d->as.message_s.message = message;
    d->as.message_s.suggestion = suggestion;
}

void diag_utf8_error(DiagnosticVec *vec, Loc loc, utf8_err error_code) {
    Diagnostic *d = diag_push(vec, loc, SEV_error, DIAG_utf8_error);
    d->as.utf8_error = error_code;
}

void diag_unrecognized(DiagnosticVec *vec, Loc loc, ch32 unrecognized) {
    Diagnostic *d = diag_push(vec, loc, SEV_error, DIAG_unrecognized);
    d->as.unrecognized = unrecognized;
}

void diag_invalid_escape(DiagnosticVec *vec, Loc loc, ch32 escape_ch) {
    Diagnostic *d = diag_push(vec, loc, SEV_warning, DIAG_invalid_escape);
    d->as.unrecognized = escape_ch;
}

// -----------------------------------------------------------------------------

void diag_unexpected_tok(DiagnosticVec *vec, Token obtained,
        TipoToken expected) {
    Diagnostic *d = diag_push(vec, obtained.loc, SEV_error,
            DIAG_unexpected_tok);
    d->as.unexpected_tok = (UnexpectedTok) {
        .expected = expected,
        .obtained = obtained.tipo,
    };
}

void diag_unexpected_tok_var(DiagnosticVec *vec, Token obtained,
    const TipoToken *expected, size_t num_expected) {
    Diagnostic *d = diag_push(vec, obtained.loc, SEV_error,
            DIAG_unexpected_tok_var);
    d->as.unexpected_tok_var = (UnexpectedTokVar) {
        .expected = expected,
        .num_expected = num_expected,
        .obtained = obtained.tipo,
    };
}

void diag_unexpected_tok_msg(DiagnosticVec *vec, Token obtained,
                const char *expected_msg) {
    Diagnostic *d = diag_push(vec, obtained.loc, SEV_error,
            DIAG_unexpected_tok_msg);
    d->as.unexpected_tok_msg = (UnexpectedTokMsg) {
        .expected_msg = expected_msg,
        .obtained = obtained.tipo,
    };
}

// -----------------------------------------------------------------------------

void diag_unexpected_type(DiagnosticVec *vec, ExprData obtained, Tipo expected) {
    Diagnostic *d = diag_push(vec, obtained.loc, SEV_error,
            DIAG_unexpected_type);
    d->as.unexpected_type = (UnexpectedType) {
        .expected = expected,
        .obtained = obtained.tipo,
    };
}

void diag_unexpected_type_msg(DiagnosticVec *vec, ExprData obtained,
    const char *message) {
    Diagnostic *d = diag_push(vec, obtained.loc, SEV_error,
            DIAG_unexpected_type_msg);
    d->as.unexpected_type_msg = (UnexpectedTypeMsg) {
        .message = message,
        .obtained = obtained.tipo,
    };
}

void diag_unexpected_type_sim(DiagnosticVec *vec, ExprData obtained,
    TipoSimples expected) {
    Diagnostic *d = diag_push(vec, obtained.loc, SEV_error,
            DIAG_unexpected_type_sim);
    d->as.unexpected_type_sim = (UnexpectedTypeSim) {
        .expected = expected,
        .obtained = obtained.tipo,
    };
}

void diag_unexpected_type_num(DiagnosticVec *vec, ExprData obtained) {
    Diagnostic *d = diag_push(vec, obtained.loc, SEV_error,
            DIAG_unexpected_type_num);
    d->as.unexpected_type_num = obtained.tipo;
}

// -----------------------------------------------------------------------------

void diag_undefined_ref(DiagnosticVec *vec, Loc loc, StringView name,
        bool is_const) {
    Diagnostic *d = diag_push(vec, loc, SEV_error, DIAG_undefined_ref);
    d->as.sym_err.name = name;
    d->as.sym_err.is_const = is_const;
}

void diag_redeclaration(DiagnosticVec *vec, Loc loc, StringView name,
        bool is_const) {
    Diagnostic *d = diag_push(vec, loc, SEV_error, DIAG_redeclaration);
    d->as.sym_err.name = name;
    d->as.sym_err.is_const = is_const;
}

void diag_incorrect_arg_count(DiagnosticVec *vec, Loc loc, StringView name,
        size_t expected, size_t obtained) {
    Diagnostic *d = diag_push(vec, loc, SEV_error, DIAG_incorrect_arg_count);
    d->as.incorrect_arg_count.name = name;
    d->as.incorrect_arg_count.expected = expected;
    d->as.incorrect_arg_count.obtained = obtained;
}
