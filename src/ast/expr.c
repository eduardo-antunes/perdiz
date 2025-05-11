#include <stddef.h>
#include <stdint.h>

#include <math.h>
#include "def/operators.h"
#include "utils/ptr_vec.h"

#include "ast.h"
#include "ast/expr.h"
#include "ast/lval.h"
#include "tipos.h"

#define ARENA_impl
#define ARENA_name   ExprArena
#define ARENA_type   Expr
#define ARENA_(name) expr_arena_##name
#include "data/arena.h"

static Expr *expr_new(Ast *ast, TipoExpr tipo) {
    Expr *e = expr_arena_new(&ast->exprs);
    e->tipo = tipo;
    return e;
}

// Funções de inicialização ----------------------------------------------------

static Expr *expr_unaria_calcula(Ast *ast, UnOp op, Expr *rhs);
static Expr *expr_binaria_calcula(Ast *ast, Expr *lhs, BinOp op, Expr *rhs);
static Expr *expr_conv_calcula(Ast *ast, Expr *expr, Tipo tipo);

Expr *expr_inteiro_new(Ast *ast, int32_t inteiro) {
    Expr *e = expr_new(ast, EXPR_inteiro);
    e->as.inteiro = inteiro;
    return e;
}

Expr *expr_real_new(Ast *ast, double real) {
    Expr *e = expr_new(ast, EXPR_real);
    e->as.real = real;
    return e;
}

Expr *expr_logico_new(Ast *ast, bool logico) {
    Expr *e = expr_new(ast, EXPR_logico);
    e->as.logico = logico;
    return e;
}

Expr *expr_carac_new(Ast *ast, ch32 ch) {
    Expr *e = expr_new(ast, EXPR_carac);
    e->as.carac = ch;
    return e;
}

Expr *expr_texto_new(Ast *ast, StringView texto) {
    Expr *e = expr_new(ast, EXPR_texto);
    e->as.texto = texto;
    return e;
}

Expr *expr_ref_new(Ast *ast, Lval *ref) {
    Expr *e = expr_new(ast, EXPR_ref);
    e->as.ref = ref;
    return e;
}

Expr *expr_call_new(Ast *ast, FunCall call) {
    Expr *e = expr_new(ast, EXPR_call);
    e->as.call = call;
    return e;
}

Expr *expr_vetor_new(Ast *ast, PtrVec *elems) {
    Expr *e = expr_new(ast, EXPR_vetor);
    e->as.vetor = elems;
    return e;
}

Expr *expr_estrutura_new(Ast *ast, PtrVec *field_exprs) {
    Expr *e = expr_new(ast, EXPR_estrutura);
    e->as.estrut = field_exprs;
    return e;
}

Expr *expr_unaria_new(Ast *ast, UnOp op, Expr *rhs) {
    Expr *e = expr_unaria_calcula(ast, op, rhs);
    if(e != NULL) return e;

    e = expr_new(ast, EXPR_unaria);
    e->as.unaria.rhs = rhs;
    e->as.unaria.op = op;
    return e;
}

Expr *expr_binaria_new(Ast *ast, Expr *lhs, BinOp op, Expr *rhs) {
    Expr *e = expr_binaria_calcula(ast, lhs, op, rhs);
    if(e != NULL) return e;

    e = expr_new(ast, EXPR_binaria);
    e->as.binaria.lhs = lhs;
    e->as.binaria.rhs = rhs;
    e->as.binaria.op = op;
    return e;
}

Expr *expr_tipo_conv_new(Ast *ast, Expr *expr, Tipo tipo) {
    Expr *e = expr_conv_calcula(ast, expr, tipo);
    if(e != NULL) return e;

    e = expr_new(ast, EXPR_tipo_conv);
    e->as.tipo_conv.expr = expr;
    e->as.tipo_conv.tipo = tipo;
    return e;
}

// Dobra de constantes unária --------------------------------------------------

#define F(op, tipo)                                    \
    if(tipo_rhs == EXPR_##tipo) {                      \
        expr_arena_pop(&ast->exprs, 1);                \
        res = expr_##tipo##_new(ast, op rhs->as.tipo); \
    }

static Expr *expr_unaria_calcula(Ast *ast, UnOp op, Expr *rhs) {
    Expr *res = NULL;
    TipoExpr tipo_rhs = rhs->tipo;
    switch(op) {
        case UNOP_mais:
            if(tipo_rhs == EXPR_inteiro || tipo_rhs == EXPR_real) res = rhs;
            break;
        case UNOP_menos:
            F(-, inteiro)
            else F(-, real);
            break;
        case UNOP_negacao:
            F(!, logico);
            break;
        case NUM_UNOP: break;
    }
    return res;
}

#undef F

// Dobra de constantes binária -------------------------------------------------

#define F(tipo_esq, op, tipo_dir, tipo_res)                          \
    if(tipo_lhs == EXPR_##tipo_esq && tipo_rhs == EXPR_##tipo_dir) { \
        expr_arena_pop(&ast->exprs, 2);                              \
        res = expr_##tipo_res##_new(ast, lhs->as.tipo_esq            \
                op rhs->as.tipo_dir);                                \
    }

#define FP(tipo_esq, func, tipo_dir, tipo_res)                       \
    if(tipo_lhs == EXPR_##tipo_esq && tipo_rhs == EXPR_##tipo_dir) { \
        expr_arena_pop(&ast->exprs, 2);                              \
        res = expr_##tipo_res##_new(ast, func(lhs->as.tipo_esq,      \
                rhs->as.tipo_dir));                                  \
    }

#define G(tipo_esq, tipo_dir, tipo_res, t)                           \
    if(tipo_lhs == EXPR_##tipo_esq && tipo_rhs == EXPR_##tipo_dir) { \
        expr_arena_pop(&ast->exprs, 2);                              \
        res = expr_##tipo_res##_new(ast, (t) lhs->as.tipo_esq        \
                / (t) rhs->as.tipo_dir);                             \
    }

#define NUM(op)                      \
    F(inteiro, op, inteiro, inteiro) \
    else F(real, op, inteiro, real)  \
    else F(inteiro, op, real, real)  \
    else F(real, op, real, real)


#define RELATIONAL(op)                \
    F(inteiro, op, inteiro, logico)   \
    else F(real, op, inteiro, logico) \
    else F(inteiro, op, real, logico) \
    else F(real, op, real, logico)

#define DIV(tipo_res, t)               \
    G(inteiro, inteiro, tipo_res, t)   \
    else G(real, inteiro, tipo_res, t) \
    else G(inteiro, real, tipo_res, t) \
    else G(real, real, tipo_res, t)


static Expr *expr_binaria_calcula(Ast *ast, Expr *lhs, BinOp op, Expr *rhs) {
    Expr *res = NULL;
    TipoExpr tipo_lhs = lhs->tipo, tipo_rhs = rhs->tipo;
    switch(op) {
        case BINOP_sum:
            NUM(+);
            break;
        case BINOP_sub:
            NUM(-);
            break;
        case BINOP_mul:
            NUM(*);
            break;
        case BINOP_exp:
            FP(inteiro, (int32_t)pow, inteiro, inteiro)
            else FP(real, pow, inteiro, real)
            else FP(inteiro, pow, real, real)
            else FP(real, pow, real, real);
            break;

        case BINOP_less:
            RELATIONAL(<);
            break;
        case BINOP_less_eq:
            RELATIONAL(<=);
            break;
        case BINOP_greater:
            RELATIONAL(>);
            break;
        case BINOP_greater_eq:
            RELATIONAL(>=);
            break;
        case BINOP_eq:
            RELATIONAL(==)
            else F(logico, ==, logico, logico)
            else F(carac, ==, carac, logico);
            break;
        case BINOP_ne:
            RELATIONAL(!=)
            else F(logico, !=, logico, logico)
            else F(carac, !=, carac, logico);
            break;
        case BINOP_div:
            DIV(real, double);
            break;
        case BINOP_idiv:
            DIV(inteiro, int32_t);
            break;
        case BINOP_mod:
            F(inteiro, %, inteiro, inteiro);
            break;
        case BINOP_disj:
            F(logico, ||, logico, logico);
            break;
        case BINOP_conj:
            F(logico, &&, logico, logico);
            break;
        case NUM_BINOP: break;
    }
    return res;
}

#undef F
#undef G
#undef NUM
#undef RELATIONAL
#undef DIV

#define F(dst, src)                                \
    if(expr->tipo == EXPR_##src) {                 \
        expr_arena_pop(&ast->exprs, 1);            \
        res = expr_##dst##_new(ast, expr->as.src); \
    }

static Expr *expr_conv_calcula(Ast *ast, Expr *expr, Tipo tipo) {
    if(tipo_inval(tipo) || tipo.cat != CAT_simples)
        return NULL;
    Expr *res = NULL;
    TipoSimples t = tipo.as.simples;
    switch(t) {
        case TIPO_inteiro:
            if(expr->tipo == EXPR_inteiro) res = expr;
            else F(inteiro, real)
            else F(inteiro, carac);
            break;
        case TIPO_real:
            if(expr->tipo == EXPR_real) res = expr;
            else F(real, inteiro)
            else F(real, carac);
            break;
        case TIPO_carac:
            if(expr->tipo == EXPR_carac) res = expr;
            else F(carac, inteiro)
            else F(carac, real);
            break;
        default:
            break; // conversão não é constante ou não é válida
    }
    return res;
}

#undef F
