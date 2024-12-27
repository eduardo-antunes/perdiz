#include <stdio.h>
#include <inttypes.h>

#include "debug.h"
#include "scanner.h"

#include "diagnostics/vec.h"
#include "diagnostics/pretty_print/core.h"

#include "strings/core.h"
#include "strings/repo.h"

#include "tipos/core.h"
#include "symbols/core.h"

void tokenize(const char *source, const char *filename) {
    DiagnosticVec diags;
    diagnostic_vec_init(&diags);
    StringRepo strings;
    string_repo_init(&strings);

    ScanState scan;
    scan_init(&scan, &strings, &diags, source);

    StringView sv;
    bool first = true;
    size_t prev_line = 0;
    while(true) {
        Token tok = scan_get_token(&scan);
        if(tok.tipo == TOK_end) break;

        Loc loc = tok.loc;
        if(loc.line > prev_line) {
            prev_line = loc.line;
            if(!first) printf("\n");
            else first = false;
            printf("--> Na linha %zu:\n", loc.line);
        }
        printf("  %02zu - %02zu: %s ", loc.col, loc.visual_length,
                token_debug_text[tok.tipo]);
        switch(tok.tipo) {
            case TOK_inteiro:
                printf(" %" PRId64 , scan.last_integral);
                break;
            case TOK_real:
                printf(" %g", scan.last_real);
                break;
            case TOK_texto:
                if(scan.last_texto == NULL) {
                    printf(" <string-nula>");
                    break;
                }
                printf("\"" STR_VIEW_FMT "\"", STR_VIEW_ARG(*scan.last_texto));
                break;
            default:
                sv = scan_get_text(&scan);
                printf("'" STR_VIEW_FMT "'", STR_VIEW_ARG(sv));
                break;
        }
        printf("\n");
    }
    diagnostics_pretty_print(&diags, filename, source);
    diagnostic_vec_free(&diags);
    string_repo_free(&strings);
}

void sym_table_print(const SymTable *table) {
    for(SymbolId sym = 0; sym < table->count; ++sym) {
        Tipo tipo = sym_table_get_tipo(table, sym);
        const StringView *name = sym_table_get_name(table, sym);
        printf("$" SYM_FMT ": ", sym);
        tipo_print(stdout, tipo);
        printf(" -> '" STR_VIEW_FMT "'\n", STR_VIEW_ARG(*name));
    }
}
