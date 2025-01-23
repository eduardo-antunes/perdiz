#pragma once

#include <stdint.h>
#include <stdbool.h>

#include "ast/expr/core.h"

typedef enum {
    VALOR_inteiro = 0,
    VALOR_real,
    VALOR_logico,
    VALOR_nulo,
} TipoValor;

typedef struct {
    union {
        int64_t inteiro;
        double real;
        bool logico;
    } as;
    TipoValor tipo;
} Valor;

#define VALOR_NULO (Valor){.tipo=VALOR_nulo}

void valor_from_expr(Valor *val, Expr *expr);
