// Quando eu escrevi esse arquivo amaldiçoado, a minha ideia era que ninguém
// jamais teria que trabalhar nele depois de mim. No entanto, não tenho bola
// de cristal. Se você está lendo isso porque precisa fazer alguma coisa aqui,
// eu espero que você me perdoe. Juro que a alternativa a essas macros do capeta
// era pior. O meu único conselho para você é que a funcionalidade de expansão
// de macros do clangd pode te ajudar a entender o código.

#include "operators.h"

#include "ast/expr/core.h"
#include "ast/expr/fold.h"
#include "ast/expr/arena.h"
#include "ast/expr/init_utils.h" // IWYU pragma: keep

// -----------------------------------------------------------------------------

Expr *expr_fold_una(ExprArena *a, UnOp op, Expr *rhs) {

# define APPLY(op, rhs_t) \
    if(rhs->tipo == EXPR_##rhs_t) {                     \
        expr_arena_pop(a, 1);                           \
        res = expr_##rhs_t##_new(a, op rhs->as. rhs_t); \
    }
# define ELSE_APPLY(op, rhs_t) else APPLY(op, rhs_t)

    Expr *res = NULL;
    switch(op) {
        case UNOP_mais:
            if(rhs->tipo == EXPR_inteiro || rhs->tipo == EXPR_real) res = rhs;
            break;
        case UNOP_menos:
            APPLY(-, inteiro)
            ELSE_APPLY(-, real);
            break;
        case UNOP_negacao:
            APPLY(!, logico);
            break;
        case NUM_UNOP: break; // impossível
    }
    return res;

# undef APPLY
# undef ELSE_APPLY
}

// Dragões aqui ----------------------------------------------------------------

Expr *expr_fold_bin(ExprArena *a, Expr *lhs, BinOp op, Expr *rhs) {

# define APPLY(lhs_t, op, rhs_t, res_t) \
    if(lhs->tipo == EXPR_##lhs_t && rhs->tipo == EXPR_##rhs_t) {       \
        expr_arena_pop(a, 2);                                          \
        res = expr_##res_t##_new(a, lhs->as. lhs_t op rhs->as. rhs_t); \
    }
# define ELSE_APPLY(lhs_t, op, rhs_t, res_t) else APPLY(lhs_t, op, rhs_t, res_t)

    Expr *res = NULL;
    switch(op) {

#  define APPLY_NUM(op) \
    APPLY(inteiro, op, inteiro, inteiro) \
    ELSE_APPLY(real, op, inteiro, real)  \
    ELSE_APPLY(inteiro, op, real, real)  \
    ELSE_APPLY(real, op, real, real)

        case BINOP_sum: APPLY_NUM(+); break;
        case BINOP_sub: APPLY_NUM(-); break;
        case BINOP_mul: APPLY_NUM(*); break;

# undef APPLY_NUM


#  define APPLY_REL(op) \
    APPLY(inteiro, op, inteiro, logico)   \
    ELSE_APPLY(real, op, inteiro, logico) \
    ELSE_APPLY(inteiro, op, real, logico) \
    ELSE_APPLY(real, op, real, logico)

        case BINOP_less:       APPLY_REL(<); break;
        case BINOP_less_eq:    APPLY_REL(<=); break;
        case BINOP_greater:    APPLY_REL(>); break;
        case BINOP_greater_eq: APPLY_REL(>=); break;

        case BINOP_eq:
            APPLY_REL(==)
            ELSE_APPLY(logico, ==, logico, logico);
            break;
        case BINOP_ne:
            APPLY_REL(!=)
            ELSE_APPLY(logico, !=, logico, logico);
            break;

#  undef APPLY_REL

#  define APPLY_DIV_CASE(lhs_t, rhs_t, res_t, t) \
    if(lhs->tipo == EXPR_##lhs_t && rhs->tipo == EXPR_##rhs_t) { \
        expr_arena_pop(a, 2);                                    \
        res = expr_##res_t##_new(a, (t) lhs->as. lhs_t           \
                / (t) rhs->as. rhs_t);                           \
    }
#  define ELSE_APPLY_DIV_CASE(lhs_t, rhs_t, res_t, t) \
    else APPLY_DIV_CASE(lhs_t, rhs_t, res_t, t)

#  define APPLY_DIV(res_t, t) \
    APPLY_DIV_CASE(inteiro, inteiro, res_t, t)   \
    ELSE_APPLY_DIV_CASE(real, inteiro, res_t, t) \
    ELSE_APPLY_DIV_CASE(inteiro, real, res_t, t) \
    ELSE_APPLY_DIV_CASE(real, real, res_t, t)

        case BINOP_div:  APPLY_DIV(real, double); break;
        case BINOP_idiv: APPLY_DIV(inteiro, int64_t); break;

#  undef APPLY_DIV_CASE
#  undef ELSE_APPLY_DIV_CASE
#  undef APPLY_DIV

        case BINOP_disj: APPLY(logico, ||, logico, logico); break;
        case BINOP_conj: APPLY(logico, &&, logico, logico); break;
        case NUM_BINOP: break; // impossível
    }
    return res;

# undef APPLY
# undef ELSE_APPLY
}
