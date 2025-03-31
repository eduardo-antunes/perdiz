#pragma once

#include "loc.h"
#include "tipos.h"
#include <stdbool.h>

// Dados que descrevem uma expressão
typedef struct {
    Loc loc;
    Tipo tipo;
    bool is_const;
} ExprData;
