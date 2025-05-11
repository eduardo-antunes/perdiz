#pragma once

#include "tipos.h"
#include "def/loc.h"
#include <stdbool.h>

// Metadados que descrevem uma expressão
typedef struct {
    Loc loc;
    Tipo tipo;
    bool is_const;
} ExprData;
