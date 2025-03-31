#pragma once

#include <stddef.h>
#include <stdbool.h>
#include "string/view.h"

// Iterador de linhas de uma string terminada em 0
typedef struct {
    const char *source;
    size_t line_num, line_length;
    bool knows_length;
} GetLines;

void getlines_init(GetLines *g, const char *text);

// Avança para uma linha numerada específica
void getlines_goto(GetLines *g, size_t line_num);

// Fornece a linha atual como um string view
StringView getlines_view(GetLines *g);
