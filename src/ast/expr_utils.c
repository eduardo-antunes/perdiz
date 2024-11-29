#include <assert.h>

#include "ast/expr.h"
#include "ast/expr_utils.h"

#include "utils/memory.h"
#include "utils/strings.h"

// Literais --------------------------------------------------------------------

Expr *expr_inteiro_new(int64_t inteiro) {
    Expr *expr = expr_new(EXPR_inteiro);
    expr->as.inteiro = inteiro;
    return expr;
}

Expr *expr_real_new(double real) {
    Expr *expr = expr_new(EXPR_real);
    expr->as.real = real;
    return expr;
}

Expr *expr_logico_new(bool logico) {
    Expr *expr = expr_new(EXPR_logico);
    expr->as.logico = logico;
    return expr;
}

Expr *expr_texto_new(const StringView *texto) {
    Expr *expr = expr_new(EXPR_texto);
    expr->as.texto = texto;
    return expr;
}

// Expressões unárias ----------------------------------------------------------

Expr *expr_unaria_new(UnOp op, Expr *rhs) {
    Expr *expr = expr_new(EXPR_unaria);
    expr->as.unaria.rhs = rhs;
    expr->as.unaria.op = op;
    return expr;
}

void expr_unaria_free(Expr *expr) {
    assert(expr->tipo == EXPR_unaria && "[?] Não é uma expressão unária");
    free_mem(expr->as.unaria.rhs);
}

// Expressões binárias ---------------------------------------------------------

Expr *expr_binaria_new(Expr *lhs, BinOp op, Expr *rhs) {
    Expr *expr = expr_new(EXPR_binaria);
    expr->as.binaria.lhs = lhs;
    expr->as.binaria.rhs = rhs;
    expr->as.binaria.op = op;
    return expr;
}

void expr_binaria_free(Expr *expr) {
    assert(expr->tipo == EXPR_binaria && "[?] Não é uma expressão binária");
    free_mem(expr->as.binaria.lhs);
    free_mem(expr->as.binaria.rhs);
}
