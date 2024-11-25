#pragma once

// Definições gerais relacionadas à diagnósticos (i.e. mensagens de erro,
// avisos) no compilador. Há vários níveis de severidade; a forma de exibição
// depende do nível específico, bem como da natureza do diagnóstico

#include <stdio.h>

#include "loc.h"
#include "utils/generic_vec.h"

typedef enum {
    SEV_error = 0,
    SEV_warning,
    SEV_hint,
} Severity;

// Tipos concretos de diagnósticos
typedef enum {
    // gerais --------------------------
    DIAG_message = 0,

   // léxicos --------------------------
    DIAG_bad_utf8,
    DIAG_unrecognized,
    DIAG_invalid_escape,

    // ---------------------------------
    NUM_DIAGS,
} TipoDiagnostic;

// Diagnóstico genérico, que sabe de qual tipo concreto é
typedef struct {
    Loc loc;
    Severity severity;
    TipoDiagnostic tipo;
} Diagnostic;

// Contexto de ocorrência e reportagem dos diagnósticos
typedef struct {
    FILE *log;
    const char *filename;
} DiagContext;

typedef void (*DiagPrinter)(const DiagContext *, const Diagnostic *);

// Inicializa um diagnóstico base. Para uso interno em diagnósticos concretos
void diagnostic_init(Diagnostic *d, Loc loc,
        Severity severity, TipoDiagnostic tipo);

// Imprime um diagnóstico, levando em consideração seu contexto e tipo concreto
void diagnostic_print(const DiagContext *ctx, const Diagnostic *d);

// Imprime um vetor de diagnósticos
void diagnostic_print_list(const DiagContext *ctx,
        const GenericVec *diagnostics);
