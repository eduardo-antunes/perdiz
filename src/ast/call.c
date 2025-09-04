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

#include "ast/call.h"
#include "ast/expr.h"
#include "ast/lval.h"

#define VEC_impl
#define VEC_name   Args
#define VEC_type   Arg
#define VEC_(name) args_vec_##name
#include "data/vec.h"

#define ARENA_impl
#define ARENA_name      ArgsArena
#define ARENA_type      Args
#define ARENA_(name)    args_arena_##name
#define ARENA_elem_init args_vec_init
#define ARENA_elem_free args_vec_free
#include "data/arena.h"

static Arg *args_push(Args *args, bool ref) {
    Arg arg = { .ref = ref };
    int i = args_vec_push(args, arg);
    return args_vec_get(args, i);
}

void args_increase(Args *args) {
    args_push(args, false);
}

void args_push_val(Args *args, Expr *expr) {
    Arg *arg = args_push(args, false);
    arg->as.val = expr;
}

void args_push_ref(Args *args, Lval *lval) {
    Arg *arg = args_push(args, true);
    arg->as.ref = lval;
}

static Arg *args_set(Args *args, int n, bool ref) {
    args_vec_set(args, n, (Arg){.ref = ref});
    return args_vec_get(args, n);
}

void args_set_val(Args *args, int n, Expr *expr) {
    Arg *arg = args_set(args, n, false);
    arg->as.val = expr;
}

void args_set_ref(Args *args, int n, Lval *lval) {
    Arg *arg = args_set(args, n, true);
    arg->as.ref = lval;
}
