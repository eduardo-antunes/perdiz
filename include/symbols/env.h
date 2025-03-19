#pragma once

// Ambiente de referenciamento; agrupa todas as amarrações (bindings) em efeito
// na instrução sendo atualmente processada. Consiste em uma pilha de escopos,
// que é percorrida do mais interno aos mais externo para resolução de nomes

#include <stddef.h>

#include "valor.h"
#include "tipos/core.h"
#include "strings/view.h"

#include "symbols/core.h"
#include "symbols/scope.h"
#include "symbols/params.h"

typedef struct {
    SymTable table;
    Scope *scope_stack;
    size_t count, capacity;
    SymbolId next_sym; // ID do próximo símbolo
} Env;

void env_init(Env *env);

void env_free(Env *env);

// Fornece a tabela de símbolos inerente ao ambiente. Essa é uma operação
// que consome o ambiente, i.e. ele se desaloca e reinicializa quando ela é
// chamada
SymTable env_move_symbols(Env *env);

// Adiciona um novo escopo vazio à pilha
void env_enter_new_scope(Env *env);

// Remove o escopo atual da pilha
void env_exit_current_scope(Env *env);

// Declara um novo identificador no escopo atual
SymbolId env_declare(Env *env, StringView name, Tipo tipo, Valor const_val);

// Declara uma nova função no escopo atual
SymbolId env_declare_func(Env *env, StringView name);

// Resolve um identificador considerando todas as amarrações no ambiente
SymbolId env_resolve(const Env *env, StringView name);

// Resolve um identificador considerando apenas o escopo atual
SymbolId env_resolve_current(const Env *env, StringView name);

// -----------------------------------------------------------------------------

// Fornece o nome de um símbolo dado seu ID
StringView env_get_name(const Env *env, SymbolId sym);

// Retorna o tipo de um símbolo dado seu ID
Tipo env_get_tipo(const Env *env, SymbolId sym);

// Retorna o valor constante de um símbolo dado seu ID
Valor env_get_const(const Env *env, SymbolId sym);

// Checa se o símbolo é uma função
bool env_is_func(Env *env, SymbolId sym);

// Retorna um ponteiro para os parâmetros de uma função declarada na tabela,
// para fins de modificação e inspeção
Params *env_get_func_params(Env *env, SymbolId func_sym);

// Define o tipo de retorno de uma função declarada na tabela
bool env_set_func_return(Env *env, SymbolId func_sym, Tipo tipo_retorno);
