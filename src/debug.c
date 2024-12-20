#include <stdio.h>
#include <inttypes.h>

#include "debug.h"
#include "scanner.h"

#include "diagnostics/vec.h"
#include "diagnostics/core.h"
#include "diagnostics/pretty_print.h"

#include "strings/core.h"
#include "strings/repo.h"

void tokenize(const char *source, const DiagContext *context) {
    DiagnosticVec diags;
    diagnostic_vec_init(&diags);
    StringRepo strings;
    string_repo_init(&strings);

    ScanState scan;
    scan_init(&scan, &strings, &diags);
    scan_set_source(&scan, source);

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
                    printf(" <inválido>");
                    break;
                }
                putchar('"');
                string_view_print(*scan.last_texto);
                putchar('"');
                break;
            default:
                putchar('\'');
                sv = scan_get_text(&scan);
                string_view_print(sv);
                putchar('\'');
                break;
        }
        printf("\n");
    }
    diagnostics_pretty_print(context, source, &diags);
    diagnostic_vec_free(&diags);
    string_repo_free(&strings);
}
