#include "ast/expr.h"
#include "ast/expr_utils.h"

#include "utils/memory.h"

Expr *expr_new(TipoExpr tipo) {
    Expr *expr = get_new(Expr);
    expr->tipo = tipo;
    return expr;
}

// Vetor de desalocadores de expressões, definidos em expr_utils.h
static const ExprDestructor expr_free_tipo[NUM_EXPR] = {
    // Literais não precisam de funções de desalocação próprias
    [ EXPR_inteiro ] = NULL,
    [ EXPR_real    ] = NULL,
    [ EXPR_logico  ] = NULL,
    [ EXPR_texto   ] = NULL,

    [ EXPR_unaria  ] = expr_unaria_free,
    [ EXPR_binaria ] = expr_binaria_free,
};

// Desaloca toda a memória alocada para uma expressão
void expr_free(Expr *expr) {
    ExprDestructor destroy = expr_free_tipo[expr->tipo];
    if(destroy != NULL) destroy(expr);
    free_mem(expr);
}
