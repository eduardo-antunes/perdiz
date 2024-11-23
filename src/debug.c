#include <stdio.h>

#include "debug.h"
#include "scanner.h"
#include "diagnostics.h"

#include "utils/generic_vec.h"
#include "utils/strings.h"

void tokenize(const char *source, const DiagContext *context) {
    GenericVec diags;
    generic_vec_init(&diags);

    ScanState scan;
    scan_init(&scan, source, &diags);

    StringView str;
    bool first = true;
    int prev_line = -1;
    while(true) {
        Token tok = scan_get_token(&scan);
        if(tok.tipo == TOK_end) break;

        Loc loc = tok.loc;
        if(loc.line > prev_line) {
            prev_line = loc.line;
            if(!first) printf("\n");
            else first = false;
            printf("--> Na linha %d:\n", loc.line);
        }
        printf("  %02d - %02d: %s", loc.col, loc.visual_length,
                token_debug_text[tok.tipo]);
        switch(tok.tipo) {
            case TOK_inteiro:
                printf(" %d", scan.last_integral);
                break;
            case TOK_real:
                printf("  %g", scan.last_real);
                break;
                break;
            default:
                str = scan_get_text(&scan);
                printf(" '%.*s'", str.length, str.text);
                break;
        }
        printf("\n");
    }
    printf("\nDiagnósticos léxicos:\n");
    diagnostic_print_list(context, &diags);
}
