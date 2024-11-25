#pragma once

// Diagnósticos concretos de propósito geral

#include "diagnostics.h"

// Diagnóstico qualquer com uma mensagem fixa ----------------------------------

typedef struct {
    Diagnostic diag;
    const char *msg;
} AnyMessage;

Diagnostic *diag_message(Loc loc, Severity sev, const char *message);

void diag_message_print(const DiagContext *ctx, const Diagnostic *d);
