#include <stdio.h>
#include <inttypes.h>

#include "diag.h"
#include "scanner.h"
#include "def/tokens.h"

void tokenize(const char *source_code) {
    DiagVec diags;
    diag_vec_init(&diags);
    StringRepo strings;
    string_repo_init(&strings);

    ScanState scan;
    scan_init(&scan, &strings, &diags);
    scan_set_source(&scan, source_code);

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
            printf("--> Na linha %d:\n", loc.line);
        }
        printf("  %02d - %02d: ", loc.col, loc.visual_length);
        if(tok.tipo >= TOK_end && tok.tipo <= TOK_const)
            printf("%s ", token_text[tok.tipo]);
        switch(tok.tipo) {
            case TOK_inteiro:
                printf("%" PRId32, tok.as.inteiro);
                break;
            case TOK_real:
                printf("%g", tok.as.real);
                break;
            case TOK_texto:
                if(tok.as.texto.text == NULL) printf("<string-nula>");
                else printf("\"" SV_FMT "\"", SV_ARG(tok.as.texto));
                break;
            default:
                sv = scan_get_text(&scan);
                printf("'" SV_FMT "'", SV_ARG(sv));
                break;
        }
        printf("\n");
    }
    // diag_vec_print(&diags);
    diag_vec_free(&diags);
    string_repo_free(&strings);
}
