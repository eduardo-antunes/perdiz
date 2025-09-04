/*
Esse arquivo é parte do compilador da linguagem perdiz.
Copyright (C) 2025  Eduardo Antunes S. Vieira <eduardoantunes986@gmail.com>

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include <stdio.h>
#include <inttypes.h>

#include "diag.h"
#include "config.h"
#include "scanner.h"
#include "def/tokens.h"

void tokenize(const char *source_code) {
    DiagVec diags;
    diag_vec_init(&diags);

    StringRepo strings;
    string_repo_init(&strings);

    Config config;
    config_default(&config);
    config.backend = BACKEND_C;

    ScanState scan;
    scan_init(&scan, &config, &strings, &diags, source_code);

    StringView sv;
    bool first = true;
    int prev_line = 0;
    while(true) {
        Token tok = scan_token(&scan);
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
            printf("%" PRId32, scan.val.inteiro);
            break;
        case TOK_real:
            printf("%g", scan.val.real);
            break;
        case TOK_texto:
            if(scan.val.texto.text == NULL) printf("<string-nula>");
            else printf("\"%s\"", SV_fmt(scan.val.texto));
            break;
        default:
            sv = scan_text(&scan);
            printf("'%s'", SV_fmt(sv));
            break;
        }
        printf("\n");
    }
    // diag_vec_print(&diags);
    diag_vec_free(&diags);
    string_repo_free(&strings);
}
