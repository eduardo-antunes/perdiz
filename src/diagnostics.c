#include <stdio.h>
#include <stddef.h>
#include <stdbool.h>

#include "colors.h"
#include "unicode.h"
#include "diagnostics.h"
#include "utils/generic_vec.h"
#include "utils/memory.h"

static void diag_init(Diagnostic *d, Loc loc, Severity severity,
        TipoDiagnostic tipo) {
    d->loc = loc;
    d->severity = severity;
    d->tipo = tipo;
}

// Impressores de diagnósticos concretos ---------------------------------------

static void print_unrecognized(const DiagContext *ctx, const Diagnostic *d) {
    Unrecognized *u = (Unrecognized *) d;
    char enc[5];
    unicode_encode_utf8(u->unrecog, enc);
    fprintf(stderr, "caractere não reconhecido '%s'", enc);
}

static void print_bad_utf8(const DiagContext *ctx, const Diagnostic *d) {
    BadUtf8 *u = (BadUtf8 *) d;
    fprintf(stderr, "codificação utf-8 inválida (%s)",
            unicode_error_msg(u->error_code));
}

// Assinatura dos impressores
typedef void (*DiagPrinter)(const DiagContext *, const Diagnostic *);

#define P(tipo) [DIAG_##tipo] = print_##tipo

// Conjunto completo de impressores
DiagPrinter printTipo [NUM_DIAGS] = {
    P ( bad_utf8     ),
    P ( unrecognized ),
};

#undef P

// Impressão de diagnósticos genéricos -----------------------------------------

// Fornece o título correspondente a um grau de severidade
const char *titleSev[] = {
    [ SEV_error ]   = "Erro"  ,
    [ SEV_warning ] = "Aviso" ,
    [ SEV_hint ]    = "Dica"  ,
};

// Fornece a cor correspondente a um grau de severidade
const char *colorSev[] = {
    [ SEV_error ]   = RED    ,
    [ SEV_warning ] = YELLOW ,
    [ SEV_hint ]    = GREEN  ,
};

// Função geral para a impressão de diagnósticos
void diagnostic_print(const DiagContext *ctx, const Diagnostic *d) {
    const char *title = titleSev[d->severity];
    const char *color = colorSev[d->severity];
    fprintf(stderr, "%s[!] %s: %s", color, title, RESET);
    printTipo[d->tipo](ctx, d); // polimorfismo em C
    fprintf(stderr, "\n%s-->%s No arquivo %s, linha %d, coluna %d\n",
            color, RESET, ctx->filename, d->loc.line, d->loc.col);
}

// Imprime uma lista de diagnósticos
void diagnostic_print_list(const DiagContext *ctx,
        const GenericVec *diagnostics) {
    bool first = true;
    for(int i = 0; i < generic_vec_size(diagnostics); ++i) {
        if(!first) printf("\n");
        else first = false;
        const Diagnostic *d = generic_vec_get(diagnostics, i);
        diagnostic_print(ctx, d);
    }
}

// "Construtores" de diagnósticos concretos ------------------------------------

Diagnostic *diag_bad_utf8(Loc loc, utf8_err error_code) {
    BadUtf8 *d = get_new(BadUtf8);
    diag_init(&d->diag, loc, SEV_error, DIAG_bad_utf8);
    d->error_code = error_code;
    return (Diagnostic *) d;
}

Diagnostic *diag_unrecognized(Loc loc, ch32 u) {
    Unrecognized *d = get_new(Unrecognized);
    diag_init(&d->diag, loc, SEV_error, DIAG_unrecognized);
    d->unrecog = u;
    return (Diagnostic *) d;
}
