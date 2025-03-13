#pragma once

#include <stddef.h>
#include <stdbool.h>
#include "tipos/core.h"

// Localização no código-fonte
typedef struct {
    size_t line, col;
    size_t visual_length;
} Loc;

// Inicializa localização de suas partes
Loc loc_from_parts(size_t line, size_t col, size_t visual_length);

// Compara localizações. Usado, por exemplo, para ordenar diagnósticos na ordem
// em que eles aparecem no código
int loc_compare(Loc a, Loc b);

// "Estende" uma localização para que inclua outra. Usado, por exemplo, para
// computar a localização de uma expressão a partir das localizações de suas
// partes integrantes
void loc_extend(Loc *recv, Loc src);

// Dados de uma expressão
typedef struct {
    Loc loc;
    Tipo tipo;
    bool is_const;
} ExprData;
