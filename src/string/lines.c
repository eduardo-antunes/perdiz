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

#include <stddef.h>
#include <stdbool.h>

#include "string/view.h"
#include "string/lines.h"

void getlines_init(GetLines *g, const char *text) {
    g->source = text;
    g->line_num = 1;
    g->knows_length = false;
}

// Calcula o tamanho da linha atual
static int getlines_current_length(GetLines *g) {
    if(g->knows_length) return g->line_length;
    int len = 0;
    while(g->source[len] != '\r' && g->source[len] != '\n') {
        if(g->source[len] == '\0') return len;
        len += 1;
    }
    // Um caso particular curioso: a quebra de linha do DOS
    if(g->source[len] == '\r' && g->source[len + 1] == '\n') len += 1;
    len += 1; // inclui a quebra de linha
    g->knows_length = true;
    g->line_length = len;
    return len;
}

// Avança para a linha seguinte
void getlines_next(GetLines *g) {
    g->source += getlines_current_length(g);
    g->line_num += 1;
    g->knows_length = false;
}

void getlines_goto(GetLines *g, int line_num) {
    while(g->line_num < line_num) getlines_next(g);
}

StringView getlines_view(GetLines *g) {
    return sv_init(g->source, getlines_current_length(g));
}
