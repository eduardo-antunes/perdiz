#include <stddef.h>
#include <stdio.h>
#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>

#include "loc.h"
#include "colors.h"
#include "diagnostics.h"
#include "utils/generic_vec.h"

#include "diags/general.h"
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
static const DiagPrinter diag_print[NUM_DIAGS] = {
    [ DIAG_message ] = diag_message_print,

    [ DIAG_bad_utf8       ] = diag_bad_utf8_print,
    [ DIAG_unrecognized   ] = diag_unrecognized_print,
    [ DIAG_invalid_escape ] = diag_invalid_escape_print,
};

// Iteração sobre linhas -------------------------------------------------------

typedef struct {
    const char *source;
    size_t line;
} LineIter;

static void line_iter_init(LineIter *iter, const char *source) {
    iter->source = source;
    iter->line = 1;
}

static void line_iter_next(LineIter *iter) {
    while(*iter->source != '\n' && *iter->source != '\r') {
        if(*iter->source == '\0') return; // fim do arquivo
        ++iter->source;
    }
    if(*iter->source == '\r' && *(iter->source + 1) == '\n') ++iter->source;
    ++iter->source; // consome a própria quebra de linha
    iter->line += 1;
}

static void line_iter_goto(LineIter *iter, size_t line) {
    assert(line >= iter->line && "[?] Operação goto inválida");
    while(iter->line < line) line_iter_next(iter);
}

static void line_iter_print_current(FILE *out, LineIter iter) {
    size_t n;
    for(n = 0; iter.source[n] != '\r' && iter.source[n] != '\n'
            && iter.source[n] != '\0'; ++n); // aqui a mágica acontece
    fwrite(iter.source, sizeof(char), n, out);
    fputc('\n', out);
}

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

// Fornece o número de dígitos de um inteiro
static size_t num_digits(size_t n) {
    size_t digits = 0;
    do {
        n /= 10;
        digits += 1;
    } while(n);
    return digits;
}

#define PRINT(f, n, ch) for(size_t _i = 0; _i < (n); ++_i) fputc(ch, f)

// Função geral para a impressão de diagnósticos
static void diagnostic_print(const DiagContext *ctx, const Diagnostic *d,
        LineIter source_lines) {
    const char *title = title_sev[d->severity];
    const char *color = color_sev[d->severity];

    // [!] <título>: <mensagem do diagnóstico concreto>
    fprint_color(ctx->log, color, "[!] %s: ", title);
    diag_print[d->tipo](ctx, d); // polimorfismo em C

    // --> No arquivo <nome>, linha <num_linha>, coluna <num>
    fputs_color(ctx->log, color, "\n--> ");
    fprintf(ctx->log, "No arquivo %s, linha %zu, coluna %zu\n",
            ctx->filename, d->loc.line, d->loc.col);

    // Quantos espaços devemos imprimir antes de cada '|' para manter tudo bem
    // alinhado? Isso depende do tamanho do número da linha
    size_t align = num_digits(d->loc.line) + 2;

    // '|'
    PRINT(ctx->log, align, ' ');
    fputs_color(ctx->log, color, "|\n");

    // <num_linha> | <linha>
    fprint_color(ctx->log, color, " %zu | ", d->loc.line);
    line_iter_goto(&source_lines, d->loc.line);
    line_iter_print_current(ctx->log, source_lines);

    // '|'
    PRINT(ctx->log, align, ' ');
    fputs_color(ctx->log, color, "|");

    // Sublinhado da parte exata que causou o problema
    PRINT(ctx->log, d->loc.col, ' ');
    fprintf(ctx->log, "%s", color);
    PRINT(ctx->log, d->loc.visual_length, '~');
    printf("%s\n", RESET);
}

#undef PRINT

// -----------------------------------------------------------------------------

// Compara diagnósticos pela sua localização
static int diag_compare(const void *ptr1, const void *ptr2) {
    // Toda essa indireção de ponteiros é necessária por uma consequência do
    // fato de que o vetor de diagnósticos contém ponteiros para diagnósticos
    // em vez das estruturas concretas
    const Diagnostic **d1 = (const Diagnostic **) ptr1;
    const Diagnostic **d2 = (const Diagnostic **) ptr2;
    return loc_compare((*d1)->loc, (*d2)->loc);
}

void diagnostic_print_list(const DiagContext *ctx,
        const char *source_code, const GenericVec *diagnostics) {
    bool first = true;
    LineIter source_lines;
    line_iter_init(&source_lines, source_code);
    generic_vec_sort(diagnostics, diag_compare); // ordenamos os diagnósticos

    for(size_t i = 0; i < generic_vec_size(diagnostics); ++i) {
        if(!first) printf("\n");
        else first = false;
        const Diagnostic *d = generic_vec_get(diagnostics, i);
        diagnostic_print(ctx, d, source_lines);
    }
}
