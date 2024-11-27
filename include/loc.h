#pragma once

#include <stddef.h>

// Localização no código
typedef struct {
    size_t line, col;
    size_t visual_length; // tamanho em colunas/codepoints
} Loc;

int loc_compare(Loc a, Loc b); // compara localizações
