#pragma once

// Um lvalue (valor à esquerda, em uma tradução livre) é um tipo especial de
// valor que se refere a um espaço de memória. Sua propriedade definidora é que
// um lvalue pode aparecer à esquerda de uma atribuição. Inclui referências a
// variáveis, a elementos de um vetor e campos de uma strutura.

#include <stddef.h>
#include <stdint.h>

#include "sym.h"
#include "tipos/fields.h"

typedef struct expr Expr;

#define LIST_lvals  \
    X(symbol)       \
    X(arr_position) \
    X(field_access)

typedef enum {
# define X(name) LVAL_##name,
    LIST_lvals
    NUM_LVAL
# undef X
} TipoLval;

typedef struct lval {
    union {
        Symbol sym;
        struct {
            struct lval *arr;
            Expr *index;
        } arr_position;
        struct {
            struct lval *estrutura;
            Tipo estrut_tipo;
            Field field;
        } field_access;
    } as;
    TipoLval tipo;
} Lval;

#define ARENA_decl
#define ARENA_name   LvalArena
#define ARENA_type   Lval
#define ARENA_(name) lval_arena_##name
#include "data/arena.h"

// -----------------------------------------------------------------------------

typedef struct ast Ast;

Lval *lval_symbol_new(Ast *ast, Symbol sym);

Lval *lval_arr_position_new(Ast *ast, Lval *arr, Expr *index);

Lval *lval_field_access_new(Ast *ast, Lval *estrutura,
        Tipo estrut_tipo, Field f);
