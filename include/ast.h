#pragma once

#include "ast/args.h"
#include "ast/expr.h"
#include "ast/lval.h"
#include "ast/stmt.h"

#include "utils/ptr_vec.h"

typedef struct ast {
    Stmt *root;
    StmtArena stmts;
    ExprArena exprs;
    LvalArena lvals;

    PtrVecArena vecs;
    ArgsArena args;
} Ast;

void ast_init(Ast *ast);
void ast_free(Ast *ast);

PtrVec *ast_vec_new(Ast *ast);
Args *ast_args_new(Ast *ast);

void ast_print(const Ast *ast);
