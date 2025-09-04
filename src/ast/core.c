/*
Esse arquivo é parte do compilador da linguagem perdiz.
Copyright (C) 2025  Eduardo Antunes S. Vieira <eduardoantunes986@gmail.com>

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "ast.h"
#include "ast/expr.h"
#include "ast/stmt.h"
#include "ast/lval.h"

#include "ast/call.h"
#include "utils/ptr_vec.h"

void ast_init(Ast *ast) {
    ast->root = NULL;
    expr_arena_init(&ast->exprs);
    stmt_arena_init(&ast->stmts);
    lval_arena_init(&ast->lvals);

    ptr_vec_arena_init(&ast->vecs);
    args_arena_init(&ast->args);
}

PtrVec *ast_vec_new(Ast *ast) {
    return ptr_vec_arena_new(&ast->vecs);
}

Args *ast_args_new(Ast *ast) {
    return args_arena_new(&ast->args);
}

void ast_free(Ast *ast) {
    ast->root = NULL;
    expr_arena_free(&ast->exprs);
    stmt_arena_free(&ast->stmts);
    lval_arena_free(&ast->lvals);

    ptr_vec_arena_free(&ast->vecs);
    args_arena_free(&ast->args);
}
