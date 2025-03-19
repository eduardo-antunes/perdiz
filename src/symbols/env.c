#include <assert.h>

#include "memory.h"
#include "strings/view.h"

#include "symbols/env.h"
#include "symbols/core.h"
#include "symbols/params.h"
#include "symbols/scope.h"

void env_init(Env *env) {
    sym_table_init(&env->table);
    env->scope_stack = NULL;
    env->count = env->capacity = 0;
    env->next_sym = 0;
}

void env_free(Env *env) {
    for(size_t i = 0; i < env->count; ++i)
        scope_free(&env->scope_stack[i]);
    free_mem(env->scope_stack);
    sym_table_free(&env->table);
    env_init(env);
}

SymTable env_move_symbols(Env *env) {
    SymTable table = env->table;
    sym_table_init(&env->table);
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

SymbolId env_declare(Env *env, StringView name, Tipo tipo, Valor const_val) {
    if(env->count == 0) env_enter_new_scope(env);
    scope_insert(&env->scope_stack[env->count - 1], name, env->next_sym);
    // A inserção do símbolo na tabela associa um ID sequencial ao nome
    // inserido; refletimos isso nos dados do ambiente
    sym_table_push(&env->table, name, tipo, const_val);
    return env->next_sym++;
}

SymbolId env_declare_func(Env *env, StringView name) {
    if(env->count == 0) env_enter_new_scope(env);
    scope_insert(&env->scope_stack[env->count - 1], name, env->next_sym);
    sym_table_push_func(&env->table, name);
    return env->next_sym++;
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

bool env_is_func(Env *env, SymbolId sym) {
    return sym_table_is_func(&env->table, sym);
}

StringView env_get_name(const Env *env, SymbolId sym) {
    return sym_table_get_name(&env->table, sym);
}

Tipo env_get_tipo(const Env *env, SymbolId sym) {
    return sym_table_get_tipo(&env->table, sym);
}

Valor env_get_const(const Env *env, SymbolId sym) {
    return sym_table_get_const(&env->table, sym);
}

Params *env_get_func_params(Env *env, SymbolId func_sym) {
    return sym_table_get_func_params(&env->table, func_sym);
}

bool env_set_func_return(Env *env, SymbolId func_sym, Tipo tipo_retorno) {
    return sym_table_set_func_return(&env->table, func_sym, tipo_retorno);
}
