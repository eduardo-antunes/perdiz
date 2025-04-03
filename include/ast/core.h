#pragma once

#include "generic_vec.h"

#include "ast/args.h"
#include "ast/expr.h"
#include "ast/lval.h"
#include "ast/stmt.h"

typedef struct ast {
    Stmt *program;
    StmtArena statements;
    ExprArena exprs;
    LvalArena lvals;

    VecArena vecs;
    ArgsArena args;
} Ast;

void ast_init(Ast *ast);

GenericVec *ast_vec_new(Ast *ast);

Args *ast_args_new(Ast *ast);

void ast_print(const Ast *ast);

void ast_free(Ast *ast);
