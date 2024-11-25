#include <stdio.h>

#include "diagnostics.h"
#include "utils/memory.h"
#include "diags/general.h"

// Diagnóstico qualquer com uma mensagem fixa ----------------------------------

Diagnostic *diag_message(Loc loc, Severity sev, const char *message) {
    AnyMessage *d = get_new(AnyMessage);
    diagnostic_init(&d->diag, loc, sev, DIAG_message);
    d->msg = message;
    return (Diagnostic *) d;
}

void diag_message_print(const DiagContext *ctx, const Diagnostic *d) {
    AnyMessage *u = (AnyMessage *) d;
    fprintf(ctx->log, "%s", u->msg);
}
