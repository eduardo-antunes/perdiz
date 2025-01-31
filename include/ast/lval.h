#pragma once

// Um lvalue (valor à esquerda, em uma tradução livre) é um tipo especial de
// valor que se refere a um espaço de memória. Sua propriedade definidora é que
// um lvalue pode aparecer à esquerda de uma atribuição. Inclui referências a
// variáveis, a elementos de um vetor e campos de uma strutura.

#include <stdint.h>
#include "symbols/core.h"

typedef struct expr Expr;

#define LIST_OF_LVALS X(symbol) X(arr_position)

typedef enum {
# define X(name) LVAL_##name,
    LIST_OF_LVALS
# undef X
    NUM_LVAL,
} TipoLval;

typedef struct lval {
    union {
        SymbolId sym;
        struct {
            struct lval *arr;
            Expr *index;
        } arr_position;
    } as;
    TipoLval tipo;
} Lval;

// -----------------------------------------------------------------------------

typedef struct lval_arena {
    struct lval_region *first, *last;
    size_t total_capacity;
} LvalArena;

void lval_arena_init(LvalArena *a);

void lval_arena_free(LvalArena *a);

Lval *lval_symbol_new(LvalArena *arena, SymbolId sym);

Lval *lval_arr_position_new(LvalArena *arena, Lval *arr, Expr *index);
