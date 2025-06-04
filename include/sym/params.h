#pragma once

// Define uma lista dinâmica de parâmetros, bem como uma arena de tais listas,
// para uso na representação de funções dentro da tabela de símbolos

#include <stddef.h>
#include <stdbool.h>

#include "tipos.h"
#include "string/view.h"

#define VEC_decl
#define VEC_name   Params
#define VEC_type   struct param_bind
#define VEC_(name) params_vec_##name
#include "data/vec.h"

#define ARENA_decl
#define ARENA_name   ParamsArena
#define ARENA_type   Params
#define ARENA_(name) params_arena_##name
#include "data/arena.h"

// Cada parâmetro em uma função é definido por seu nome, tipo, forma de passagem
// (valor ou referência) e posição (definida implicitamente)
void params_push(Params *params, StringView name, Tipo tipo, bool ref);

// Diz se um parâmetro posicional é passado por referência
bool params_is_ref(const Params *params, int pos);

// Fornece o tipo correspondente a um parâmetro posicional
Tipo params_get_tipo(const Params *params, int pos);

// Fornece o nome correspondente a um parâmetro posicional
StringView params_get_name(const Params *params, int pos);

// Fornece a posição de um parâmetro nomeado
int params_get_pos(const Params *params, StringView name);

// Imprime a lista de parâmetros de forma legível
void params_print(const Params *params);
