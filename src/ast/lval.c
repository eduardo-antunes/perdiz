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

#include <stddef.h>

#include "ast.h"
#include "sym.h"
#include "ast/lval.h"
#include "tipos/fields.h"

#define ARENA_impl
#define ARENA_name   LvalArena
#define ARENA_type   Lval
#define ARENA_(name) lval_arena_##name
#include "data/arena.h"

Lval *lval_new(Ast *ast, TipoLval tipo) {
    Lval *val = lval_arena_new(&ast->lvals);
    val->tipo = tipo;
    return val;
}

// -----------------------------------------------------------------------------

Lval *lval_sym_new(Ast *ast, Symbol sym) {
    Lval *val = lval_new(ast, LVAL_sym);
    val->as.sym = sym;
    return val;
}

Lval *lval_arr_new(Ast *ast, Lval *arr, Expr *index) {
    Lval *val = lval_new(ast, LVAL_arr);
    val->as.arr.base = arr;
    val->as.arr.index = index;
    return val;
}

Lval *lval_estrut_new(Ast *ast, Lval *estrutura, Field f) {
    Lval *val = lval_new(ast, LVAL_estrut);
    val->as.estrut.base = estrutura;
    val->as.estrut.field = f;
    return val;
}
