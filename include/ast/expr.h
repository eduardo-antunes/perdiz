#pragma once

// Define a forma de representação utilizada para expressões na AST

#include <stdint.h>
#include <stdbool.h>

#include "unicode.h"
#include "operators.h"
#include "generic_vec.h"
#include "string/view.h"

#include "ast/lval.h"

#define LIST_OF_EXPRS \
    X(inteiro)        \
    X(real)           \
    X(logico)         \
    X(carac)          \
    X(texto)          \
    X(ref)            \
    X(func_call)      \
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

typedef struct {
    SymbolId sym;
    GenericVec *args; // expressões (por valor) ou lvals (por referência)
} FunCall;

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
        FunCall func_call;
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

typedef struct ast Ast;

Expr *expr_inteiro_new(Ast *ast, int64_t inteiro);

Expr *expr_real_new(Ast *ast, double real);

Expr *expr_logico_new(Ast *ast, bool logico);

Expr *expr_carac_new(Ast *ast, ch32 ch);

Expr *expr_texto_new(Ast *ast, StringView text);

Expr *expr_ref_new(Ast *ast, Lval *ref);

Expr *expr_vetor_new(Ast *ast, GenericVec *elems);

Expr *expr_unaria_new(Ast *ast, UnOp op, Expr *rhs);

Expr *expr_binaria_new(Ast *ast, Expr *lhs, BinOp op, Expr *rhs);

Expr *expr_func_call_new(Ast *ast, FunCall func_call);
