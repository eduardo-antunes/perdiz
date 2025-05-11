#pragma once

// Define a forma de representação utilizada para expressões na AST

#include <stdint.h>
#include <stdbool.h>

#include "sym.h"
#include "tipos.h"

#include "utils/unicode.h"
#include "utils/ptr_vec.h"

#include "def/operators.h"
#include "string/view.h"

#include "ast/args.h"
#include "ast/lval.h"

#define LIST_exprs \
    X(inteiro)     \
    X(real)        \
    X(logico)      \
    X(carac)       \
    X(texto)       \
    X(ref)         \
    X(call)        \
    X(vetor)       \
    X(estrutura)   \
    X(unaria)      \
    X(binaria)     \
    X(tipo_conv)

typedef enum {
# define X(name) EXPR_##name,
    LIST_exprs
    NUM_EXPR
# undef X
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
    Symbol sym;
    Args *args;
} FunCall;

typedef struct {
    struct expr *expr;
    Tipo tipo;
} ExprConv;

typedef struct expr {
    union {
        int32_t inteiro;
        double real;
        bool logico;
        ch32 carac;
        StringView texto; // string internalizada
        struct lval *ref; // referência a um espaço de memória

        FunCall call;
        PtrVec *vetor;  // ponteiros para expressões
        PtrVec *estrut; // ponteiros para expressões
        ExprUnaria unaria;
        ExprBinaria binaria;
        ExprConv tipo_conv;
    } as;
    TipoExpr tipo; // etiqueta de tipo
} Expr;

#define ARENA_decl
#define ARENA_name   ExprArena
#define ARENA_type   Expr
#define ARENA_(name) expr_arena_##name
#include "data/arena.h"

// -----------------------------------------------------------------------------

typedef struct ast Ast;

Expr *expr_inteiro_new(Ast *ast, int32_t inteiro);

Expr *expr_real_new(Ast *ast, double real);

Expr *expr_logico_new(Ast *ast, bool logico);

Expr *expr_carac_new(Ast *ast, ch32 ch);

Expr *expr_texto_new(Ast *ast, StringView text);

Expr *expr_ref_new(Ast *ast, Lval *ref);

Expr *expr_call_new(Ast *ast, FunCall call);

Expr *expr_vetor_new(Ast *ast, PtrVec *elems);

Expr *expr_estrutura_new(Ast *ast, PtrVec *field_exprs);

Expr *expr_unaria_new(Ast *ast, UnOp op, Expr *rhs);

Expr *expr_binaria_new(Ast *ast, Expr *lhs, BinOp op, Expr *rhs);

Expr *expr_tipo_conv_new(Ast *ast, Expr *expr, Tipo tipo);
