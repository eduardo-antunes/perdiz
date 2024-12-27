#pragma once

#include <stddef.h>

typedef struct {
    size_t line, col;
    size_t visual_length;
} Loc;

// Compara localizações. Usado, por exemplo, para ordenar diagnósticos na ordem
// em que eles aparecem no código
int loc_cmp(Loc a, Loc b);

// "Estende" uma localização para que inclua outra. Usado, por exemplo, para
// computar a localização de uma expressão a partir das localizações de suas
// partes integrantes
void loc_extend(Loc *recv, Loc src);
