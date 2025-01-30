#include "valor.h"
#include "operators.h"
#include "utils/vec.h"

#include "ast/expr/core.h"
#include "ast/lval/core.h"

#include "ast/expr/fold.h"
#include "ast/expr/arena.h"
#include "ast/expr/init_utils.h"

// Aloca uma expressão genérica na arena e inicializa seus atributos básicos
static Expr *expr_new(ExprArena *expr_arena, TipoExpr tipo) {
    Expr *expr = expr_arena_new(expr_arena);
    expr->tipo = tipo;
    return expr;
}

Expr *expr_inteiro_new(ExprArena *expr_arena, int64_t inteiro) {
    Expr *expr = expr_new(expr_arena, EXPR_inteiro);
    expr->as.inteiro = inteiro;
    return expr;
}

Expr *expr_real_new(ExprArena *expr_arena, double real) {
    Expr *expr = expr_new(expr_arena, EXPR_real);
    expr->as.real = real;
    return expr;
}

Expr *expr_logico_new(ExprArena *expr_arena, bool logico) {
    Expr *expr = expr_new(expr_arena, EXPR_logico);
    expr->as.logico = logico;
    return expr;
}

Expr *expr_valor_new(ExprArena *arena, Valor val) {
    switch(val.tipo) {
        case VALOR_inteiro: return expr_inteiro_new(arena, val.as.inteiro);
        case VALOR_real: return expr_real_new(arena, val.as.real);
        case VALOR_logico: return expr_logico_new(arena, val.as.logico);
        default: return NULL;
    }
}

Expr *expr_carac_new(ExprArena *arena, ch32 ch) {
    Expr *expr = expr_new(arena, EXPR_carac);
    expr->as.carac = ch;
    return expr;
}

Expr *expr_texto_new(ExprArena *expr_arena, StringView texto) {
    Expr *expr = expr_new(expr_arena, EXPR_texto);
    expr->as.texto = texto;
    return expr;
}

Expr *expr_ref_new(ExprArena *expr_arena, Lval *ref) {
    Expr *expr = expr_new(expr_arena, EXPR_ref);
    expr->as.ref = ref;
    return expr;
}

Expr *expr_vetor_new(ExprArena *expr_arena, GenericVec *elems) {
    Expr *expr = expr_new(expr_arena, EXPR_vetor);
    expr->as.vetor = elems;
    return expr;
}

Expr *expr_unaria_new(ExprArena *expr_arena, UnOp op, Expr *rhs) {
    Expr *expr = expr_fold_una(expr_arena, op, rhs);
    if(expr != NULL) return expr;

    expr = expr_new(expr_arena, EXPR_unaria);
    expr->as.unaria.rhs = rhs;
    expr->as.unaria.op = op;
    return expr;
}

Expr *expr_binaria_new(ExprArena *expr_arena, Expr *lhs, BinOp op, Expr *rhs) {
    Expr *expr = expr_fold_bin(expr_arena, lhs, op, rhs);
    if(expr != NULL) return expr;

    expr = expr_new(expr_arena, EXPR_binaria);
    expr->as.binaria.lhs = lhs;
    expr->as.binaria.rhs = rhs;
    expr->as.binaria.op = op;
    return expr;
}
