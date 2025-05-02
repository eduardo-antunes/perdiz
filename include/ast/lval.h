#pragma once

// Um lvalue (valor à esquerda, em uma tradução livre) é um tipo especial de
// valor que se refere a um espaço de memória. Sua propriedade definidora é que
// um lvalue pode aparecer à esquerda de uma atribuição. Inclui referências a
// variáveis, a elementos de um vetor e campos de uma strutura.

#include <stddef.h>
#include <stdint.h>

#include "fields.h"
#include "sym/core.h"

typedef struct expr Expr;

#define LIST_OF_LVALS \
    X(symbol)         \
    X(arr_position)   \
    X(field_access)

typedef enum {
# define X(name) LVAL_##name,
    LIST_OF_LVALS
    NUM_LVAL
# undef X
} TipoLval;

typedef struct lval {
    union {
        SymbolId sym;
        struct {
            struct lval *arr;
            Expr *index;
        } arr_position;
        struct {
            struct lval *estrutura;
            Tipo estrut_tipo;
            FieldId field;
        } field_access;
    } as;
    TipoLval tipo;
} Lval;

// -----------------------------------------------------------------------------

typedef struct {
    struct lval_region *first, *last;
    size_t total_capacity;
} LvalArena;

void lval_arena_init(LvalArena *a);

void lval_arena_free(LvalArena *a);

typedef struct ast Ast;

Lval *lval_symbol_new(Ast *ast, SymbolId sym);

Lval *lval_arr_position_new(Ast *ast, Lval *arr, Expr *index);

Lval *lval_field_access_new(Ast *ast, Lval *estrutura, Tipo estrut_tipo,
        FieldId f);
