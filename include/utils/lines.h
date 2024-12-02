#pragma once

// Iterador que permite percorrer strings terminadas com o byte nulo linha a
// linha, o que é útil principalmente na reportagem de diagnósticos. É capaz
// apenas de avançar e não de retroceder!

#include <stddef.h>
#include <stdbool.h>
#include "utils/strings.h"

typedef struct {
    const char *text;
    size_t current_line, current_line_len;
    bool cached_len;
} LineIter;

void line_iter_init(LineIter *iter, const char *text);

// Fornece o tamanho da linha atual, em bytes
size_t line_iter_current_length(LineIter *iter);

// Avança para a próxima linha, retornando quantos bytes foram percorridos
void line_iter_next(LineIter *iter);

// Avança para uma linha específica
void line_iter_goto(LineIter *iter, size_t line);

// Fornece a linha atual como um string view
StringView line_iter_view(LineIter *iter);
