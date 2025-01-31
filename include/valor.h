#pragma once

// Define uma representação para valores que podem ser computados em tempo de
// compilação. Tal representação é essencial para a implementação da otimização
// de propagação de constantes, que, por sua vez, tem grande contribuição
// também para a usabilidade da linguage, substituindo o #define de C

#include <stdint.h>
#include <stdbool.h>

typedef struct expr Expr;
typedef struct expr_arena ExprArena;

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

// -----------------------------------------------------------------------------

#define VALOR_NULO (Valor){.tipo=VALOR_nulo}

Valor valor_from_expr(Expr *expr);

Expr *valor_to_expr(ExprArena *a, Valor val);
