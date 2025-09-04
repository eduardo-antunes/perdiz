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

#pragma once

#include "ast/call.h"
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
