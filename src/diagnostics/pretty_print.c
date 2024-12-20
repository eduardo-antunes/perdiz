#include <assert.h>
#include <stddef.h>

#include "colors.h"
#include "diagnostics/syn.h"
#include "unicode.h"

#include "strings/lines.h"
#include "strings/core.h"

#include "diagnostics/vec.h"
#include "diagnostics/core.h"
#include "diagnostics/pretty_print.h"

typedef void (*DiagPrinter)(const DiagContext *, const Diagnostic *);

// Impressão de diagnósticos específicos ---------------------------------------

static void print_any_message(const DiagContext *ctx, const Diagnostic *diag) {
    fprintf(ctx->log, "%s", diag->as.message);
}

static void print_bad_utf8(const DiagContext *ctx, const Diagnostic *diag) {
    fprintf(ctx->log, "codificação utf-8 inválida (erro: %s)",
            unicode_error_msg(diag->as.utf8_error));
}

static void print_unrecognized(const DiagContext *ctx, const Diagnostic *diag) {
    char enc[5];
    unicode_encode_utf8(diag->as.unrecognized, enc);
    fprintf(ctx->log, "caractere não reconhecido '%s'", enc);
}

static void print_invalid_escape(const DiagContext *ctx, const Diagnostic *diag) {
    char enc[5];
    unicode_encode_utf8(diag->as.unrecognized, enc);
    fprintf(ctx->log, "sequência de escape '\\%s' é inválida", enc);
}

// Tabelas de funções de impressão ---------------------------------------------

static const DiagPrinter print_diag [NUM_DIAGS] = {
    [ DIAG_any_message        ] = print_any_message,
    [ DIAG_bad_utf8           ] = print_bad_utf8,
    [ DIAG_unrecognized       ] = print_unrecognized,
    [ DIAG_invalid_escape     ] = print_invalid_escape,

    [ DIAG_unexpected_tok     ] = print_unexpected_tok,
    [ DIAG_unexpected_tok_msg ] = print_unexpected_tok_msg,
};

static const DiagPrinter suggest_diag [NUM_DIAGS] = {
    [ DIAG_any_message        ] = NULL,
    [ DIAG_bad_utf8           ] = NULL,
    [ DIAG_unrecognized       ] = NULL,
    [ DIAG_invalid_escape     ] = NULL,

    [ DIAG_unexpected_tok     ] = suggest_unexpected_tok,
    [ DIAG_unexpected_tok_msg ] = suggest_unexpected_tok_msg,
};

// Impressão de diagnósticos no geral ------------------------------------------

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

// Macro simples para impressão repetida do mesmo caractere
#define PRINT(f, n, ch) for(size_t _i = 0; _i < (n); ++_i) fputc(ch, f)

// Função geral para a impressão de diagnósticos
static void diagnostic_print(const DiagContext *ctx, const Diagnostic *d,
        LineIter *source_lines) {
    const char *title = title_sev[d->severity];
    const char *color = color_sev[d->severity];

    // [!] <título>: <mensagem do diagnóstico concreto>
    fprint_color(ctx->log, color, "[!] %s: ", title);
    print_diag[d->tipo](ctx, d);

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
    line_iter_goto(source_lines, d->loc.line);
    StringView line = line_iter_view(source_lines);
    string_view_fprint(ctx->log, line);
    // Adiciona uma quebra de linha se necessário
    if(!string_view_endswith_newline(line))
        fprintf(ctx->log, "\n");

    // '|'
    PRINT(ctx->log, align, ' ');
    fputs_color(ctx->log, color, "|");

    // Sublinhado da parte exata que causou o problema
    PRINT(ctx->log, d->loc.col, ' ');
    fprintf(ctx->log, "%s", color);
    PRINT(ctx->log, d->loc.visual_length, '~');
    fprintf(ctx->log, "%s\n", RESET);

    // Opcionalmente, uma sugestão abaixo de tudo isso
    DiagPrinter s = suggest_diag[d->tipo];
    if(s != NULL) {
        s(ctx, d);
        fprintf(ctx->log, "\n");
    }
}

#undef PRINT

// Interface pública -----------------------------------------------------------

void diagnostics_pretty_print(const DiagContext *ctx, const char *source_code,
        const DiagnosticVec *diagnostics) {
    bool first = true;
    LineIter source_lines;
    line_iter_init(&source_lines, source_code);
    diagnostic_vec_sort(diagnostics); // diagnósticos na ordem de ocorrência

    for(size_t i = 0; i < diagnostic_vec_size(diagnostics); ++i) {
        if(!first) fprintf(ctx->log, "\n");
        else first = false;
        const Diagnostic *d = diagnostic_vec_get(diagnostics, i);
        diagnostic_print(ctx, d, &source_lines);
    }
}
