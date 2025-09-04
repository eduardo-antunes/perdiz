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

#include <assert.h>

#include "def/loc.h"
#include "utils/ansi.h"
#include "string/view.h"
#include "string/lines.h"

#include "diag.h"
#include "diag/print.h"

typedef void (*DiagPrintFn)(const Diagnostic *);

static const DiagPrintFn print_diag[NUM_DIAGS] = {
# define X(name) [ DIAG_##name ] = diag_##name##_print,
    LIST_diags
# undef X
};

static const DiagPrintFn suggest_diag [NUM_DIAGS] = {
# define X(name) [ DIAG_##name ] = diag_##name##_suggest,
    NULL, // maioria dos tipos de diagnósticos não define sugestão
    LIST_diags_s
# undef X
};

const char *title_sev[] = {
    [ SEV_error   ] = "Erro"  ,
    [ SEV_warning ] = "Aviso" ,
    [ SEV_hint    ] = "Dica"  ,
};

const char *color_sev[] = {
    [ SEV_error   ] = COLOR_bright_red    ,
    [ SEV_warning ] = COLOR_bright_yellow ,
    [ SEV_hint    ] = COLOR_bright_green  ,
};

// -----------------------------------------------------------------------------

static int num_digits(int n) {
    int digits = 0;
    do {
        n /= 10;
        digits += 1;
    } while(n);
    return digits;
}

static bool endswith_newline(StringView sv) {
    if(sv.len == 0) return false;
    int i = sv.len - 1;
    if(i > 0 && sv.text[i] == '\0') i -= 1;
    return sv.text[i] == '\n' || sv.text[i] == '\r';
}

static inline void eputc_rep(char ch, int n) {
    for(int i = 0; i < n; ++i) eputc(ch);
}

static void diag_print(const Diagnostic *d, const char *f, GetLines *src) {
    const char *color = color_sev[d->sev];
    eprintf("%s[!] %s: " COLOR_reset, color, title_sev[d->sev]);
    print_diag[d->tipo](d);
    if(d->loc.col < 0 || d->loc.line < 0 || d->loc.visual_length < 0) {
        eprintf("\n%s--> " COLOR_reset "No arquivo %s\n", color, f);
        return;
    }

    eprintf("\n%s--> " COLOR_reset "No arquivo %s, linha %d, coluna %d\n",
            color, f, d->loc.line, d->loc.col);
    int align = num_digits(d->loc.line) + 2;
    eputc_rep(' ', align);
    eprintf("%s|\n %d | " COLOR_reset, color, d->loc.line);

    getlines_goto(src, d->loc.line);
    StringView line = getlines_view(src);
    eprintf("%.*s", line.len, line.text);
    if(!endswith_newline(line))
        eputc('\n');

    // Sublinhado da parte exata que causou o problema
    eputc_rep(' ', align);
    eprintf("%s|", color);
    eputc_rep(' ', d->loc.col);
    eputc_rep('~', d->loc.visual_length);
    eprintf("\n" COLOR_reset);

    // Sugestão opcional abaixo de tudo
    DiagPrintFn suggest = suggest_diag[d->tipo];
    if(suggest != NULL) {
        suggest(d);
        eprintf("\n");
    }
}

// Interface pública -----------------------------------------------------------

void diag_vec_print(const DiagVec *vec, const char *filename,
        const char *source) {
    bool first = true;
    GetLines source_lines;
    getlines_init(&source_lines, source);
    diag_vec_sort(vec); // ordem coerente

    for(int i = 0; i < vec->count; ++i) {
        if(!first) eputc('\n');
        else first = false;
        diag_print(&vec->contents[i], filename, &source_lines);
    }
}
