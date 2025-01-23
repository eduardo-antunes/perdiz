#include "ast/expr/core.h"
#include "valor.h"

void valor_from_expr(Valor *val, Expr *expr) {
    switch(expr->tipo) {
        case EXPR_inteiro:
            val->tipo = VALOR_inteiro;
            val->as.inteiro = expr->as.inteiro;
            break;
        case EXPR_real:
            val->tipo = VALOR_real;
            val->as.real = expr->as.real;
            break;
        case EXPR_logico:
            val->tipo = VALOR_logico;
            val->as.logico = expr->as.logico;
            break;
        default:
            val->tipo = VALOR_nulo;
    }
}
