#pragma once

// Define a representação de L-values na AST. L-values são análogos a
// expressões (nessa linguagem, todo L-value é inclusive também uma expressão
// válida), mas são definidos por sua capacidade de aparecer do lado esquerdo de
// uma atribuição. Em outras palavras, correspondem a um espaço de memória.

#include <stdint.h>

#include "symbols/core.h"
typedef struct expr Expr;

#define LIST_OF_LVALUES \
    X(sym)              \
    X(arr_position)

typedef enum {
# define X(name) LVAL_##name,
    LIST_OF_LVALUES
# undef X
    NUM_LVAL,
} TipoLvalue;

typedef struct {
    struct lval *arr;
    Expr *index;
} ArrPosition;

typedef struct lval {
    union {
        SymbolId sym;
        ArrPosition arr_position;
    } as;
    TipoLvalue tipo;
} Lval;
