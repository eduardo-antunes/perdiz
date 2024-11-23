#pragma once

// Definições gerais relacionadas à diagnósticos (i.e. mensagens de erro,
// avisos) no compilador. Há vários níveis de severidade; a forma de exibição
// depende do nível específico, bem como da natureza do diagnóstico

#include "loc.h"
#include "unicode.h"
#include "utils/generic_vec.h"

typedef enum {
    SEV_error = 0,
    SEV_warning,
    SEV_hint,
} Severity;

// Tipos concretos de diagnósticos
typedef enum {
    DIAG_bad_utf8 = 0,
    DIAG_unrecognized,
    NUM_DIAGS,
} TipoDiagnostic;

// Diagnóstico genérico, que sabe de qual tipo concreto é
typedef struct {
    Loc loc;
    Severity severity;
    TipoDiagnostic tipo;
} Diagnostic;

// Contexto de ocorrência dos diagnósticos
typedef struct {
    const char *filename;
} DiagContext;

void diagnostic_print(const DiagContext *ctx, const Diagnostic *d);

void diagnostic_print_list(const DiagContext *ctx,
        const GenericVec *diagnostics);

// Diagnósticos concretos ------------------------------------------------------

// Erro de codificação UTF-8
typedef struct {
    Diagnostic diag;
    utf8_err error_code;
} BadUtf8;

Diagnostic *diag_bad_utf8(Loc loc, utf8_err error_code);

// Caractere não reconhecido
typedef struct {
    Diagnostic diag;
    ch32 unrecog;
} Unrecognized;

Diagnostic *diag_unrecognized(Loc loc, ch32 u);
