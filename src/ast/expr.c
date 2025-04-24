#include <stddef.h>
#include <stdint.h>

#include "math.h"
#include "memory.h"
#include "operators.h"
#include "generic_vec.h"

#include "ast/core.h"
#include "ast/expr.h"
#include "ast/lval.h"
#include "tipos.h"

// Definição do alocador estilo arena ------------------------------------------

typedef struct expr_region {
    struct expr_region *next;
    size_t count, capacity;
    Expr contents[];
} ExprRegion;

static ExprRegion *expr_region_new(size_t capacity) {
    ExprRegion *r = reallocate(NULL, 1, sizeof(ExprRegion)
            + capacity * sizeof(Expr)); // alocação do vetor de expressões
    r->next = NULL;
    r->count = 0;
    r->capacity = capacity;
    return r;
}

static void expr_region_free(ExprRegion *r) {
    free_mem(r);
}

// -----------------------------------------------------------------------------

void expr_arena_init(ExprArena *a) {
    a->first = a->last = NULL;
    a->total_capacity = 0;
}

void expr_arena_free(ExprArena *a) {
    ExprRegion *ptr = a->first, *aux;
    while(ptr != NULL) {
        aux = ptr->next;
        expr_region_free(ptr);
        ptr = aux;
    }
    expr_arena_init(a);
}

#define INITIAL_CAP   32
#define GROWTH_FACTOR 2

static Expr *expr_new(ExprArena *a, TipoExpr tipo) {
    // Verificamos se há memória suficiente para a nova alocação. Caso não
    // haja, alocamos uma nova região ao final da lista encadeada
    if(a->last == NULL || a->last->count + 1 > a->last->capacity) {
        size_t new_cap = (a->total_capacity == 0) ? INITIAL_CAP
            : (GROWTH_FACTOR - 1) * a->total_capacity;
        ExprRegion *r = expr_region_new(new_cap);

        if(a->last != NULL) {
            a->last->next = r;
            a->last = r;
        } else a->first = a->last = r;
        a->total_capacity += new_cap;
    }
    // Alocamos a nova expressão do final da última região
    Expr *e = &a->last->contents[a->last->count++];
    e->tipo = tipo;
    return e;
}

#undef INITIAL_CAP
#undef GROWTH_FACTOR

static void expr_arena_pop(ExprArena *a) {
    if(a->last != NULL && a->last->count > 0)
        --a->last->count;
}

static void expr_arena_pop2(ExprArena *a) {
    if(a->last != NULL && a->last->count > 1)
        a->last->count -= 2;
}

// Funções de inicialização ----------------------------------------------------

static Expr *expr_unaria_calcula(Ast *ast, UnOp op, Expr *rhs);
static Expr *expr_binaria_calcula(Ast *ast, Expr *lhs, BinOp op, Expr *rhs);
static Expr *expr_conv_calcula(Ast *ast, Expr *expr, Tipo tipo);

Expr *expr_inteiro_new(Ast *ast, int64_t inteiro) {
    Expr *e = expr_new(&ast->exprs, EXPR_inteiro);
    e->as.inteiro = inteiro;
    return e;
}

Expr *expr_real_new(Ast *ast, double real) {
    Expr *e = expr_new(&ast->exprs, EXPR_real);
    e->as.real = real;
    return e;
}

Expr *expr_logico_new(Ast *ast, bool logico) {
    Expr *e = expr_new(&ast->exprs, EXPR_logico);
    e->as.logico = logico;
    return e;
}

Expr *expr_carac_new(Ast *ast, ch32 ch) {
    Expr *e = expr_new(&ast->exprs, EXPR_carac);
    e->as.carac = ch;
    return e;
}

Expr *expr_texto_new(Ast *ast, StringView texto) {
    Expr *e = expr_new(&ast->exprs, EXPR_texto);
    e->as.texto = texto;
    return e;
}

Expr *expr_ref_new(Ast *ast, Lval *ref) {
    Expr *e = expr_new(&ast->exprs, EXPR_ref);
    e->as.ref = ref;
    return e;
}

Expr *expr_call_new(Ast *ast, FunCall call) {
    Expr *e = expr_new(&ast->exprs, EXPR_call);
    e->as.call = call;
    return e;
}

Expr *expr_vetor_new(Ast *ast, GenericVec *elems) {
    Expr *e = expr_new(&ast->exprs, EXPR_vetor);
    e->as.vetor = elems;
    return e;
}

Expr *expr_estrutura_new(Ast *ast, GenericVec *field_exprs) {
    Expr *e = expr_new(&ast->exprs, EXPR_estrutura);
    e->as.estrut = field_exprs;
    return e;
}

Expr *expr_unaria_new(Ast *ast, UnOp op, Expr *rhs) {
    Expr *e = expr_unaria_calcula(ast, op, rhs);
    if(e != NULL) return e;

    e = expr_new(&ast->exprs, EXPR_unaria);
    e->as.unaria.rhs = rhs;
    e->as.unaria.op = op;
    return e;
}

Expr *expr_binaria_new(Ast *ast, Expr *lhs, BinOp op, Expr *rhs) {
    Expr *e = expr_binaria_calcula(ast, lhs, op, rhs);
    if(e != NULL) return e;

    e = expr_new(&ast->exprs, EXPR_binaria);
    e->as.binaria.lhs = lhs;
    e->as.binaria.rhs = rhs;
    e->as.binaria.op = op;
    return e;
}

Expr *expr_tipo_conv_new(Ast *ast, Expr *expr, Tipo tipo) {
    Expr *e = expr_conv_calcula(ast, expr, tipo);
    if(e != NULL) return e;

    e = expr_new(&ast->exprs, EXPR_tipo_conv);
    e->as.tipo_conv.expr = expr;
    e->as.tipo_conv.tipo = tipo;
    return e;
}

// Dobra de constantes unária --------------------------------------------------

#define F(op, tipo)                                    \
    if(tipo_rhs == EXPR_##tipo) {                      \
        expr_arena_pop(&ast->exprs);                   \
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
        expr_arena_pop2(&ast->exprs);                                \
        res = expr_##tipo_res##_new(ast, lhs->as.tipo_esq            \
                op rhs->as.tipo_dir);                                \
    }

#define FP(tipo_esq, func, tipo_dir, tipo_res)                       \
    if(tipo_lhs == EXPR_##tipo_esq && tipo_rhs == EXPR_##tipo_dir) { \
        expr_arena_pop2(&ast->exprs);                                \
        res = expr_##tipo_res##_new(ast, func(lhs->as.tipo_esq,      \
                rhs->as.tipo_dir));                                  \
    }

#define G(tipo_esq, tipo_dir, tipo_res, t)                           \
    if(tipo_lhs == EXPR_##tipo_esq && tipo_rhs == EXPR_##tipo_dir) { \
        expr_arena_pop2(&ast->exprs);                                \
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
            FP(inteiro, (int64_t)pow, inteiro, inteiro)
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
            DIV(inteiro, int64_t);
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
        expr_arena_pop(&ast->exprs);               \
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
