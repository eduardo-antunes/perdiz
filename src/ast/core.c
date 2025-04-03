#include "ast/core.h"
#include "ast/expr.h"
#include "ast/stmt.h"
#include "ast/lval.h"

#include "ast/args.h"
#include "generic_vec.h"

void ast_init(Ast *ast) {
    ast->program = NULL;
    expr_arena_init(&ast->exprs);
    stmt_arena_init(&ast->statements);
    lval_arena_init(&ast->lvals);

    vec_arena_init(&ast->vecs);
    args_arena_init(&ast->args);
}

GenericVec *ast_vec_new(Ast *ast) {
    return vec_arena_new(&ast->vecs);
}

Args *ast_args_new(Ast *ast) {
    return args_arena_new(&ast->args);
}

void ast_free(Ast *ast) {
    ast->program = NULL;
    expr_arena_free(&ast->exprs);
    stmt_arena_free(&ast->statements);
    lval_arena_free(&ast->lvals);

    vec_arena_free(&ast->vecs);
    args_arena_free(&ast->args);
}
