#pragma once

#include "diagnostics/vec.h"
#include "diagnostics/core.h"

// Impressão legível e agradável de uma coleção de diagnósticos
void diagnostics_pretty_print(const DiagContext *ctx, const char *source_code,
        const DiagnosticVec *diagnostics);
