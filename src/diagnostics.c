#include <stdio.h>
#include <stdbool.h>

#include "colors.h"
#include "diagnostics.h"
#include "diags/general.h"
#include "utils/generic_vec.h"

#include "diags/lexical.h"

void diagnostic_init(Diagnostic *d, Loc loc, Severity severity,
        TipoDiagnostic tipo) {
    d->loc = loc;
    d->severity = severity;
    d->tipo = tipo;
}

// Esse vetor permite que a função genérica de impressão de diagnósticos saiba
// como imprimir aquilo que é relativo a diagnósticos concretos específicos. É
// essencial que contenha todas as funções de impressão
DiagPrinter diag_print[NUM_DIAGS] = {
    [ DIAG_message ] = diag_message_print,

    [ DIAG_bad_utf8       ] = diag_bad_utf8_print,
    [ DIAG_unrecognized   ] = diag_unrecognized_print,
    [ DIAG_invalid_escape ] = diag_invalid_escape_print,
};

// Impressão de diagnósticos genéricos -----------------------------------------

// Fornece o título correspondente a um grau de severidade
const char *title_sev[] = {
    [ SEV_error ]   = "Erro"  ,
    [ SEV_warning ] = "Aviso" ,
    [ SEV_hint ]    = "Dica"  ,
};

// Fornece a cor correspondente a um grau de severidade
const char *color_sev[] = {
    [ SEV_error ]   = RED    ,
    [ SEV_warning ] = YELLOW ,
    [ SEV_hint ]    = GREEN  ,
};

// Função geral para a impressão de diagnósticos
void diagnostic_print(const DiagContext *ctx, const Diagnostic *d) {
    const char *title = title_sev[d->severity];
    const char *color = color_sev[d->severity];

    fprintf(ctx->log, "%s[!] %s: %s", color, title, RESET);
    diag_print[d->tipo](ctx, d); // polimorfismo em C
    fprintf(ctx->log, "\n%s-->%s No arquivo %s, linha %zu, coluna %zu\n",
            color, RESET, ctx->filename, d->loc.line, d->loc.col);
}

// Imprime uma lista de diagnósticos
void diagnostic_print_list(const DiagContext *ctx,
        const GenericVec *diagnostics) {
    bool first = true;
    for(size_t i = 0; i < generic_vec_size(diagnostics); ++i) {
        if(!first) printf("\n");
        else first = false;
        const Diagnostic *d = generic_vec_get(diagnostics, i);
        diagnostic_print(ctx, d);
    }
}
