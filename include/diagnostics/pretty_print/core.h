#pragma once

// A forma padrão de relatar diagnósticos ao programador é imprimí-los de
// maneira clara e agradável; esse módulo define isso de maneira geral

#include "diagnostics/vec.h"

#define eprintf(...) fprintf(stderr, __VA_ARGS__)

// Para que diagnósticos de tipos diferentes sejam impressos de forma distinta,
// são definidos impressores específicos para cada um. Tais impressores devem
// seguir essa assinatura
typedef void (*DiagPrinter)(const Diagnostic *);

void diagnostics_pretty_print(const DiagnosticVec *diags, const char *filename,
    const char *source_code);
