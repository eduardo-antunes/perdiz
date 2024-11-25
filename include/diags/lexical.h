#pragma once

#include "unicode.h"
#include "diagnostics.h"

// Diagnósticos concretos emitidos pela análise léxica

// Erro de codificação UTF-8 ---------------------------------------------------

typedef struct {
    Diagnostic diag;
    utf8_err error_code;
} BadUtf8;

Diagnostic *diag_bad_utf8(Loc loc, utf8_err error_code);

void diag_bad_utf8_print(const DiagContext *ctx, const Diagnostic *d);

// Caractere não reconhecido ---------------------------------------------------

typedef struct {
    Diagnostic diag;
    ch32 unrecog;
} Unrecognized;

Diagnostic *diag_unrecognized(Loc loc, ch32 unrecog);

void diag_unrecognized_print(const DiagContext *ctx, const Diagnostic *d);

// Sequência de escape inválida ------------------------------------------------

typedef struct {
    Diagnostic diag;
    ch32 escape_ch;
} InvalidEscape;

Diagnostic *diag_invalid_escape(Loc loc, ch32 escape_ch);

void diag_invalid_escape_print(const DiagContext *ctx, const Diagnostic *d);
