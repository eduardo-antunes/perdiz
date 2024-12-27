#include "ast/expr/core.h"
#include "ast/expr/arena.h"
#include "ast/expr/init_utils.h"

// Aloca uma expressão genérica na arena e inicializa seus atributos básicos
static Expr *expr_new(ExprArena *expr_arena, TipoExpr tipo) {
    Expr *expr = expr_arena_get_new(expr_arena);
    expr->tipo = tipo;
    return expr;
}

Expr *expr_inteiro_new(ExprArena *expr_arena, uint64_t inteiro) {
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

Expr *expr_texto_new(ExprArena *expr_arena, const StringView *texto) {
    Expr *expr = expr_new(expr_arena, EXPR_texto);
    expr->as.texto = texto;
    return expr;
}

Expr *expr_sym_new(ExprArena *expr_arena, SymbolId sym) {
    Expr *expr = expr_new(expr_arena, EXPR_sym);
    expr->as.sym = sym;
    return expr;
}

Expr *expr_vetor_new(ExprArena *expr_arena, Expr **items, size_t num_items) {
    Expr *expr = expr_new(expr_arena, EXPR_vetor);
    expr->as.vetor.items = items;
    expr->as.vetor.num_items = num_items;
    return expr;
}

Expr *expr_unaria_new(ExprArena *expr_arena, UnOp op, Expr *rhs) {
    Expr *expr = expr_new(expr_arena, EXPR_unaria);
    expr->as.unaria.rhs = rhs;
    expr->as.unaria.op = op;
    return expr;
}

Expr *expr_binaria_new(ExprArena *expr_arena, Expr *lhs, BinOp op, Expr *rhs) {
    Expr *expr = expr_new(expr_arena, EXPR_binaria);
    expr->as.binaria.lhs = lhs;
    expr->as.binaria.rhs = rhs;
    expr->as.binaria.op = op;
    return expr;
}
