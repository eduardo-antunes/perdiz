#include "valor.h"
#include "ast/expr.h"

Valor valor_from_expr(Expr *expr) {
    Valor val;
    switch(expr->tipo) {
        case EXPR_inteiro:
            val.tipo = VALOR_inteiro;
            val.as.inteiro = expr->as.inteiro;
            break;
        case EXPR_real:
            val.tipo = VALOR_real;
            val.as.real = expr->as.real;
            break;
        case EXPR_logico:
            val.tipo = VALOR_logico;
            val.as.logico = expr->as.logico;
            break;
        default:
            val.tipo = VALOR_nulo;
    }
    return val;
}

Expr *valor_to_expr(ExprArena *a, Valor val) {
    switch(val.tipo) {
        case VALOR_inteiro : return expr_inteiro_new(a, val.as.inteiro);
        case VALOR_real    : return expr_real_new(a, val.as.real);
        case VALOR_logico  : return expr_logico_new(a, val.as.logico);
        case VALOR_nulo    : return NULL;
    }
    __builtin_unreachable(); // gcc
}
