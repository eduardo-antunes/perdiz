#pragma once

// Define uma representação para valores que podem ser computados em tempo de
// compilação. Tal representação é essencial para a implementação da otimização
// de propagação de constantes, que, por sua vez, tem grande contribuição
// também para a usabilidade da linguage, substituindo o #define de C

#include <stdint.h>
#include <stdbool.h>
#include "utils/unicode.h"

typedef struct expr Expr;
typedef struct ast Ast;

typedef enum {
    VALOR_inteiro,
    VALOR_real,
    VALOR_carac,
    VALOR_logico,
    VALOR_nulo,
} TipoValor;

typedef struct {
    union {
        int32_t inteiro;
        double real;
        bool logico;
        ch32 carac;
    } as;
    TipoValor tipo;
} Valor;

#define VALOR_NULO (Valor){.tipo=VALOR_nulo}

Valor valor_from_expr(Expr *expr);
Expr *valor_to_expr(Ast *ast, Valor val);
