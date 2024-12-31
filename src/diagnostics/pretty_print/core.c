#include <assert.h>
#include <stddef.h>

#include "ansi.h"
#include "strings/view.h"
#include "strings/lines.h"

#include "diagnostics/vec.h"
#include "diagnostics/core.h"

#include "diagnostics/pretty_print/core.h"
#include "diagnostics/pretty_print/printers.h"

static const DiagPrinter print_diag[NUM_DIAGS] = {
# define X(name) [ DIAG_##name ] = diag_##name##_print,
    LIST_OF_DIAGNOSTICS
# undef X
};

static const DiagPrinter suggest_diag [NUM_DIAGS] = {
    NULL, // maioria dos tipos de diagnósticos não define sugestão
# define X(name) [ DIAG_##name ] = diag_##name##_suggest,
    LIST_OF_DIAGNOSTICS_WITH_SUGGEST
# undef X
};

// Fornece o título correspondente a um grau de severidade
const char *title_sev[] = {
    [ SEV_error   ] = "Erro"  ,
    [ SEV_warning ] = "Aviso" ,
    [ SEV_hint    ] = "Dica"  ,
};

// Fornece a cor correspondente a um grau de severidade
const char *color_sev[] = {
    [ SEV_error   ] = COLOR_bright_red    ,
    [ SEV_warning ] = COLOR_bright_yellow ,
    [ SEV_hint    ] = COLOR_bright_green  ,
};

// -----------------------------------------------------------------------------

// Fornece o número de dígitos de um inteiro
static size_t num_digits(size_t n) {
    size_t digits = 0;
    do {
        n /= 10;
        digits += 1;
    } while(n);
    return digits;
}

// Imprime um caracte n vezes. Bem simples
static inline void repeat(size_t n, char ch) {
    for(size_t i = 0; i < n; ++i) fputc(ch, stderr);
}

// Função geral para a impressão de diagnósticos
static void diagnostic_print(const Diagnostic *d, const char *filename,
        LineIter *source_lines) {
    const char *title = title_sev[d->severity];
    const char *color = color_sev[d->severity];

    // [!] <título>: <mensagem do diagnóstico concreto>
    eprintf("%s[!] %s: " COLOR_reset, color, title);
    print_diag[d->tipo](d);

    // --> No arquivo <nome>, linha <num_linha>, coluna <num>
    eprintf("\n%s--> " COLOR_reset, color);
    eprintf("No arquivo %s, linha %zu, coluna %zu\n",
            filename, d->loc.line, d->loc.col);

    // Quantos espaços devemos imprimir antes de cada '|' para manter tudo bem
    // alinhado? Isso depende do tamanho do número da linha
    size_t align = num_digits(d->loc.line) + 2;

    repeat(align, ' ');
    eprintf("%s|\n" COLOR_reset, color);

    // <num_linha> | <linha>
    eprintf("%s %zu | " COLOR_reset, color, d->loc.line);
    line_iter_goto(source_lines, d->loc.line);
    StringView line = line_iter_view(source_lines);
    eprintf(STR_VIEW_FMT, STR_VIEW_ARG(line));
    // Adiciona uma quebra de linha se necessário
    if(!string_view_endswith_newline(line))
        eprintf("\n");

    repeat(align, ' ');
    eprintf("%s|" COLOR_reset, color);

    // Sublinhado da parte exata que causou o problema
    repeat(d->loc.col, ' ');
    eprintf("%s", color);
    repeat(d->loc.visual_length, '~');
    eprintf("\n" COLOR_reset);

    // Opcionalmente, uma sugestão abaixo de tudo isso
    DiagPrinter suggest = suggest_diag[d->tipo];
    if(suggest != NULL) {
        suggest(d);
        eprintf("\n");
    }
}

// Interface pública -----------------------------------------------------------

void diagnostics_pretty_print(const DiagnosticVec *diagnostics,
        const char *filename, const char *source_code) {
    bool first = true;
    LineIter source_lines;
    line_iter_init(&source_lines, source_code);
    diagnostic_vec_sort(diagnostics); // diagnósticos na ordem de ocorrência

    for(size_t i = 0; i < diagnostic_vec_size(diagnostics); ++i) {
        if(!first) eprintf("\n");
        else first = false;
        const Diagnostic *d = diagnostic_vec_get(diagnostics, i);
        diagnostic_print(d, filename, &source_lines);
    }
}
