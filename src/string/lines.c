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
static size_t getlines_current_length(GetLines *g) {
    if(g->knows_length) return g->line_length;
    size_t len = 0;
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

void getlines_goto(GetLines *g, size_t line_num) {
    while(g->line_num < line_num) getlines_next(g);
}

StringView getlines_view(GetLines *g) {
    return sv_init(g->source, getlines_current_length(g));
}
