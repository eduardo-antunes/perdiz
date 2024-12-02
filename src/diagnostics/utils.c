#include "loc.h"
#include "diagnostics/core.h"
#include "diagnostics/vec.h"

// Inicializa os atributos básicos de um diagnóstico
static void diagnostic_init(Diagnostic *d, Loc loc, Severity severity,
        TipoDiagnostic tipo) {
    d->loc = loc;
    d->severity = severity;
    d->tipo = tipo;
}

void diagnostic_push_any_message(DiagnosticVec *vec, Loc loc, Severity sev,
        const char *message) {
    Diagnostic *d = diagnostic_vec_push(vec);
    diagnostic_init(d, loc, sev, DIAG_any_message);
    d->as.message = message;
}

void diagnostic_push_bad_utf8(DiagnosticVec *vec, Loc loc, utf8_err error_code) {
    Diagnostic *d = diagnostic_vec_push(vec);
    diagnostic_init(d, loc, SEV_error, DIAG_bad_utf8);
    d->as.utf8_error = error_code;
}

void diagnostic_push_unrecognized(DiagnosticVec *vec, Loc loc, ch32 unrecognized) {
    Diagnostic *d = diagnostic_vec_push(vec);
    diagnostic_init(d, loc, SEV_error, DIAG_unrecognized);
    d->as.unrecognized = unrecognized;
}

void diagnostic_push_invalid_escape(DiagnosticVec *vec, Loc loc, ch32 escape_ch) {
    Diagnostic *d = diagnostic_vec_push(vec);
    diagnostic_init(d, loc, SEV_warning, DIAG_invalid_escape);
    d->as.unrecognized = escape_ch;
}
