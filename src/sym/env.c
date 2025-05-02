#include <assert.h>

#include "memory.h"
#include "string/view.h"

#include "sym/env.h"
#include "sym/core.h"
#include "sym/params.h"
#include "sym/scope.h"

void env_init(Env *env) {
    st_init(&env->table);
    env->scope_stack = NULL;
    env->count = env->capacity = 0;
    env->next_sym = 0;
}

void env_free(Env *env) {
    for(size_t i = 0; i < env->count; ++i)
        scope_free(&env->scope_stack[i]);
    free_mem(env->scope_stack);
    st_free(&env->table);
    env_init(env);
}

SymTable env_move_symbols(Env *env) {
    SymTable table = env->table;
    st_init(&env->table);
    env_free(env);
    return table;
}

#define INITIAL_CAP   8
#define GROWTH_FACTOR 2

void env_enter_new_scope(Env *env) {
    if(env->count + 1 > env->capacity) {
        size_t cap = (env->capacity == 0) ?
            INITIAL_CAP : env->capacity * GROWTH_FACTOR;
        env->scope_stack = reallocate(env->scope_stack, cap, sizeof(Scope));
        env->capacity = cap;
    }
    scope_init(&env->scope_stack[env->count]);
    env->count += 1;
}

#undef INITIAL_CAP
#undef GROWTH_FACTOR

void env_exit_current_scope(Env *env) {
    if(env->count == 0) return; // ambiente vazio
    scope_free(&env->scope_stack[env->count - 1]);
    env->count -= 1;
}

SymbolId env_resolve(const Env *env, StringView name) {
    if(env->count == 0) return NO_SYMBOL;
    // Percorremos a pilha do topo (escopo mais interno) à base (escopo mais
    // externo) checando se a amarração existe
    size_t i = env->count;
    do {
        i -= 1;
        SymbolId sym = scope_get(&env->scope_stack[i], name);
        if(sym != NO_SYMBOL) return sym; // encontrado
    } while(i != 0);
    return NO_SYMBOL; // não encontrado
}

SymbolId env_resolve_current(const Env *env, StringView name) {
    if(env->count == 0) return NO_SYMBOL; // vazio
    return scope_get(&env->scope_stack[env->count - 1], name);
}

// -----------------------------------------------------------------------------

static SymbolId env_push(Env *env, StringView name) {
    if(env->count == 0) env_enter_new_scope(env);
    scope_insert(&env->scope_stack[env->count - 1], name, env->next_sym);
    return env->next_sym++;
}

SymbolId env_push_var(Env *env, StringView name, Tipo tipo) {
    SymbolId id = env_push(env, name);
    st_push_var(&env->table, name, tipo);
    return id;
}

SymbolId env_push_ref(Env *env, StringView name, Tipo tipo) {
    SymbolId id = env_push(env, name);
    st_push_ref(&env->table, name, tipo);
    return id;
}

SymbolId env_push_const(Env *env, StringView name, Tipo tipo, Valor val) {
    SymbolId id = env_push(env, name);
    st_push_const(&env->table, name, tipo, val);
    return id;
}

SymbolId env_push_func(Env *env, StringView name) {
    SymbolId id = env_push(env, name);
    st_push_func(&env->table, name);
    return id;
}

SymbolId env_push_tipo(Env *env, StringView name, Tipo tipo) {
    SymbolId id = env_push(env, name);
    st_push_tipo(&env->table, name, tipo);
    return id;
}

StringView env_get_name(const Env *env, SymbolId sym) {
    return st_get_name(&env->table, sym);
}

Tipo env_get_tipo(const Env *env, SymbolId sym) {
    return st_get_tipo(&env->table, sym);
}

void env_set_tipo(Env *env, SymbolId sym, Tipo tipo) {
    st_set_tipo(&env->table, sym, tipo);
}

CategoriaSym env_get_categoria(const Env *env, SymbolId sym) {
    return st_get_categoria(&env->table, sym);
}

Valor env_get_const(const Env *env, SymbolId sym) {
    return st_get_const(&env->table, sym);
}

Params *env_get_func_params(Env *env, SymbolId sym) {
    return st_get_func_params(&env->table, sym);
}
