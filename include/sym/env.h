#pragma once

// Ambiente de referenciamento; agrupa todas as amarrações (bindings) em efeito
// na instrução sendo atualmente processada. Consiste em uma pilha de escopos,
// que é percorrida do mais interno aos mais externo para resolução de nomes

#include <stddef.h>

#include "sym.h"
#include "tipos.h"

#include "sym/func.h"
#include "def/valor.h"
#include "string/view.h"

#define VEC_decl
#define VEC_name   ScopeVec
#define VEC_type   Scope
#define VEC_(name) scope_vec_##name
#define VEC_elem_init(e) scope_init(e)
#define VEC_elem_free(e) scope_free(e)
#include "sym/scope.h" // IWYU pragma: keep
#include "data/vec.h"

typedef struct {
    SymTable table;
    ScopeVec scope_stack; // pilha de escopos
    Symbol next_sym; // próximo ID de símbolo na tabela
} Env;

void env_init(Env *env);
void env_free(Env *env);

// Carrega os símbolos públicos de uma tabela externa no escopo global
void env_include(Env *env, const SymTable *tab);

// Fornece a tabela de símbolos inerente ao ambiente. Essa é uma operação
// que consome o ambiente, i.e. ele se desaloca e reinicializa
SymTable env_move_symbols(Env *env);

// Adiciona um novo escopo vazio à pilha
void env_enter_new_scope(Env *env);

// Remove o escopo atual da pilha
void env_exit_current_scope(Env *env);

// Resolve um identificador considerando todas as amarrações no ambiente
Symbol env_resolve(const Env *env, StringView name);

// Resolve um identificador considerando apenas o escopo atual
Symbol env_resolve_current(const Env *env, StringView name);

// -----------------------------------------------------------------------------

Symbol env_push_var(Env *env, StringView name, Tipo tipo);

Symbol env_push_ref(Env *env, StringView name, Tipo tipo);

Symbol env_push_const(Env *env, StringView name, Tipo tipo, Valor val);

Symbol env_push_func(Env *env, StringView name, Loc decl_loc);

Symbol env_push_tipo(Env *env, StringView name, Tipo tipo);

StringView env_get_name(const Env *env, Symbol sym);

Tipo env_get_tipo(const Env *env, Symbol sym);

void env_set_tipo(Env *env, Symbol sym, Tipo tipo);

CategoriaSym env_get_categoria(const Env *env, Symbol sym);

Valor env_get_const(const Env *env, Symbol sym);

Params *env_get_func_params(Env *env, Symbol func_sym);

Loc env_get_func_loc(Env *env, Symbol func_sym);

bool env_func_is_impl(Env *env, Symbol func_sym);

void env_func_set_impl(Env *env, Symbol func_sym);
