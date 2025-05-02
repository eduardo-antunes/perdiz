#pragma once

// Ambiente de referenciamento; agrupa todas as amarrações (bindings) em efeito
// na instrução sendo atualmente processada. Consiste em uma pilha de escopos,
// que é percorrida do mais interno aos mais externo para resolução de nomes

#include <stddef.h>

#include "fields.h"
#include "tipos.h"
#include "valor.h"
#include "string/view.h"

#include "sym/core.h"
#include "sym/scope.h"
#include "sym/params.h"

typedef struct {
    SymTable table;
    Scope *scope_stack;
    size_t count, capacity;
    SymbolId next_sym; // ID do próximo símbolo
} Env;

void env_init(Env *env);

void env_free(Env *env);

// Fornece a tabela de símbolos inerente ao ambiente. Essa é uma operação
// que consome o ambiente, i.e. ele se desaloca e reinicializa
SymTable env_move_symbols(Env *env);

// Adiciona um novo escopo vazio à pilha
void env_enter_new_scope(Env *env);

// Remove o escopo atual da pilha
void env_exit_current_scope(Env *env);

// Resolve um identificador considerando todas as amarrações no ambiente
SymbolId env_resolve(const Env *env, StringView name);

// Resolve um identificador considerando apenas o escopo atual
SymbolId env_resolve_current(const Env *env, StringView name);

// -----------------------------------------------------------------------------

SymbolId env_push_var(Env *env, StringView name, Tipo tipo);

SymbolId env_push_ref(Env *env, StringView name, Tipo tipo);

SymbolId env_push_const(Env *env, StringView name, Tipo tipo, Valor val);

SymbolId env_push_func(Env *env, StringView name);

SymbolId env_push_tipo(Env *env, StringView name, Tipo tipo);

StringView env_get_name(const Env *env, SymbolId sym);

Tipo env_get_tipo(const Env *env, SymbolId sym);

void env_set_tipo(Env *env, SymbolId sym, Tipo tipo);

CategoriaSym env_get_categoria(const Env *env, SymbolId sym);

Valor env_get_const(const Env *env, SymbolId sym);

Params *env_get_func_params(Env *env, SymbolId func_sym);
