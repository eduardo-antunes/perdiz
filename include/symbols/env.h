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

typedef struct {
    SymTable table;
    Scope *scope_stack;
    size_t count, capacity;
    SymbolId next_sym; // ID do próximo símbolo
} Env;

void env_init(Env *env);

// Desaloca o ambiente de referenciamento, retornando a tabela de símbolos
// utilizada. O invocador assume propriedade de memória da tabela
SymTable env_free(Env *env) __attribute((warn_unused_result));

// Adiciona um novo escopo vazio à pilha
void env_enter_new_scope(Env *env);

// Remove o escopo atual da pilha
void env_exit_current_scope(Env *env);

// Declara um novo identificador no escopo atual
SymbolId env_declare(Env *env, StringView name, Tipo tipo, Valor const_val);

// Resolve um identificador considerando todas as amarrações no ambiente
SymbolId env_resolve(const Env *env, StringView name);

// Resolve um identificador considerando apenas o escopo atual
SymbolId env_resolve_current(const Env *env, StringView name);

// Retorna o tipo de um símbolo dado seu ID
Tipo env_get_tipo(const Env *env, SymbolId sym);

// Retorna o valor constante de um símbolo dado seu ID
Valor env_get_const(const Env *env, SymbolId sym);
