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

#include "sym.h"
#include "sym/env.h"
#include "sym/func.h"
#include "sym/scope.h"
#include "string/view.h"

#define VEC_impl
#define VEC_name   ScopeVec
#define VEC_type   Scope
#define VEC_(name) scope_vec_##name
#define VEC_elem_init(e) scope_init(e)
#define VEC_elem_free(e) scope_free(e)
#include "data/vec.h"

void env_init(Env *env) {
    st_init(&env->table);
    scope_vec_init(&env->scope_stack);
    env->next_sym = 0;
}

void env_free(Env *env) {
    st_free(&env->table);
    scope_vec_free(&env->scope_stack);
    env_init(env);
}

static Symbol env_push(Env *env, StringView name) {
    if(env->scope_stack.count == 0) env_enter_new_scope(env);
    Scope *current = scope_vec_top(&env->scope_stack);
    scope_insert(current, name, env->next_sym);
    return env->next_sym++;
}

void env_include(Env *env, const SymTable *src) {
    for(int i = 0; i < src->public.count; ++i) {
        Symbol sym = src->public.contents[i];
        StringView name = st_get_name(src, sym);
        st_copy_from(&env->table, src, sym);
        env_push(env, name);
    }
}

SymTable env_move_symbols(Env *env) {
    SymTable table = env->table;
    st_init(&env->table);
    env_free(env);
    return table;
}

void env_enter_new_scope(Env *env) {
    scope_vec_push(&env->scope_stack);
}

void env_exit_current_scope(Env *env) {
    scope_vec_pop(&env->scope_stack);
}

Symbol env_resolve(const Env *env, StringView name) {
    // Percorremos a pilha do topo (escopo mais interno) à base (escopo mais
    // externo) checando se a amarração existe
    for(int i = env->scope_stack.count - 1; i >= 0; --i) {
        Scope *current = scope_vec_get(&env->scope_stack, i);
        Symbol sym = scope_get(current, name);
        if(sym != NO_SYMBOL) return sym; // encontrado
    }
    return NO_SYMBOL; // não encontrado
}

Symbol env_resolve_current(const Env *env, StringView name) {
    if(env->scope_stack.count == 0) return NO_SYMBOL;
    Scope *current = scope_vec_top(&env->scope_stack);
    return scope_get(current, name);
}

// -----------------------------------------------------------------------------

Symbol env_push_var(Env *env, StringView name, Tipo tipo) {
    Symbol id = env_push(env, name);
    st_push_var(&env->table, name, tipo);
    return id;
}

Symbol env_push_ref(Env *env, StringView name, Tipo tipo) {
    Symbol id = env_push(env, name);
    st_push_ref(&env->table, name, tipo);
    return id;
}

Symbol env_push_const(Env *env, StringView name, Tipo tipo, Valor val) {
    Symbol id = env_push(env, name);
    st_push_const(&env->table, name, tipo, val);
    if(env->scope_stack.count == 1)
        st_make_public(&env->table, id);
    return id;
}

Symbol env_push_func(Env *env, StringView name, Loc decl_loc) {
    Symbol id = env_push(env, name);
    st_push_func(&env->table, name, decl_loc);
    if(env->scope_stack.count == 1)
        st_make_public(&env->table, id);
    return id;
}

Symbol env_push_tipo(Env *env, StringView name, Tipo tipo) {
    Symbol id = env_push(env, name);
    st_push_tipo(&env->table, name, tipo);
    return id;
}

StringView env_get_name(const Env *env, Symbol sym) {
    return st_get_name(&env->table, sym);
}

Tipo env_get_tipo(const Env *env, Symbol sym) {
    return st_get_tipo(&env->table, sym);
}

void env_set_tipo(Env *env, Symbol sym, Tipo tipo) {
    st_set_tipo(&env->table, sym, tipo);
}

CategoriaSym env_get_categoria(const Env *env, Symbol sym) {
    return st_get_categoria(&env->table, sym);
}

Valor env_get_const(const Env *env, Symbol sym) {
    return st_get_const(&env->table, sym);
}

Params *env_get_func_params(Env *env, Symbol sym) {
    return st_get_func_params(&env->table, sym);
}

Loc env_get_func_loc(Env *env, Symbol func_sym) {
    return st_get_func_loc(&env->table, func_sym);
}

bool env_func_is_impl(Env *env, Symbol func_sym) {
    return st_func_is_impl(&env->table, func_sym);
}

void env_func_set_impl(Env *env, Symbol func_sym) {
    st_func_set_impl(&env->table, func_sym);
}
