#pragma once

// Definições gerais relacionadas à diagnósticos (i.e. mensagens de erro,
// avisos) no compilador. Todo diagnóstico é definido por sua localização,
// severidade e natureza específica

#include <stdio.h>

#include "loc.h"
#include "unicode.h"
#include "diagnostics/syn.h"

typedef struct diag_vec DiagnosticVec;

typedef enum {
    SEV_error = 0,
    SEV_warning,
    SEV_hint,
} Severity;

// Tipos concretos de diagnósticos
typedef enum {
    // Gerais, genéricos
    DIAG_any_message = 0,

   // Léxicos
    DIAG_bad_utf8,
    DIAG_unrecognized,
    DIAG_invalid_escape,

    // Sintáticos
    DIAG_unexpected_tok,
    DIAG_unexpected_tok_msg,

    // Semânticos
    DIAG_undefined_ref,

    NUM_DIAGS,
} TipoDiagnostic;

// Representação de diagnósticos
typedef struct diag {
    Loc loc;
    Severity severity;
    TipoDiagnostic tipo;

    // Tipos específicos de diagnósticos
    union {
        const char *message; // string estática, mensagem qualquer
        utf8_err utf8_error; // erro de UTF-8
        ch32 unrecognized;   // caractere/escape não reconhecido

        UnexpectedTok unexpected_tok;
        UnexpectedTokMsg unexpected_tok_msg;
    } as;
} Diagnostic;

// Contexto de ocorrência e reportagem dos diagnósticos
typedef struct ctx {
    FILE *log;
    const char *filename;
} DiagContext;
