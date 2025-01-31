#pragma once

// Define a forma de representação utilizada para expressões na AST

#include <stdint.h>
#include <stdbool.h>

#include "utils/vec.h"
#include "strings/view.h"

#include "unicode.h"
#include "operators.h"
#include "ast/lval/core.h"

#define LIST_OF_EXPRS \
    X(inteiro)        \
    X(real)           \
    X(logico)         \
    X(carac)          \
    X(texto)          \
    X(ref)            \
    X(vetor)          \
    X(unaria)         \
    X(binaria)

typedef enum {
# define X(name) EXPR_##name,
    LIST_OF_EXPRS
# undef X
    NUM_EXPR,
} TipoExpr;

typedef struct {
    struct expr *rhs;
    UnOp op;
} ExprUnaria;

typedef struct {
    struct expr *lhs, *rhs;
    BinOp op;
} ExprBinaria;

typedef struct expr {
    union {
        int64_t inteiro;
        double real;
        bool logico;
        ch32 carac;
        StringView texto; // string internalizada
        struct lval *ref; // referência a um espaço de memória

        GenericVec *vetor; // ponteiros para expressões
        ExprUnaria unaria;
        ExprBinaria binaria;
    } as;
    TipoExpr tipo; // etiqueta de tipo
} Expr;

// -----------------------------------------------------------------------------

typedef struct expr_arena {
    struct expr_region *first, *last;
    size_t total_capacity;
} ExprArena;

void expr_arena_init(ExprArena *a);

void expr_arena_free(ExprArena *a);

// -----------------------------------------------------------------------------

Expr *expr_inteiro_new(ExprArena *a, int64_t inteiro);

Expr *expr_real_new(ExprArena *a, double real);

Expr *expr_logico_new(ExprArena *a, bool logico);

Expr *expr_carac_new(ExprArena *a, ch32 ch);

Expr *expr_texto_new(ExprArena *a, StringView text);

Expr *expr_ref_new(ExprArena *a, Lval *ref);

Expr *expr_vetor_new(ExprArena *a, GenericVec *elems);

Expr *expr_unaria_new(ExprArena *a, UnOp op, Expr *rhs);

Expr *expr_binaria_new(ExprArena *a, Expr *lhs, BinOp op, Expr *rhs);
