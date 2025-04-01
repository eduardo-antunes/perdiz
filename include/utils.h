#pragma once

#include "loc.h"
#include "tipos.h"
#include <stdbool.h>

typedef struct {
    Loc loc;
    Tipo tipo;
    bool is_const;
} ExprData;

