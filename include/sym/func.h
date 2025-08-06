#pragma once

// Define os dados associados a cada função na tabela de símbolos

#include <stddef.h>
#include <stdbool.h>

#include "tipos.h"
#include "def/loc.h"
#include "string/view.h"

#define VEC_decl
#define VEC_name   ParamsVec
#define VEC_type   struct param_bind
#define VEC_(name) params_vec_##name
#include "data/vec.h"

typedef struct {
    ParamsVec vec;
    bool variadic;
} Params;

void params_init(Params *params);
void params_free(Params *params);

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

// Torna a lista de parâmetros variádica
void params_set_variadic(Params *params);

bool params_is_variadic(const Params *params);

int params_get_count(const Params *params);

// Imprime a lista de parâmetros de forma legível
void params_print(const Params *params);

// -----------------------------------------------------------------------------

typedef struct {
    Params params; // parâmetros da função
    bool impl;     // foi implementada?
    Loc loc;       // localização de sua primeira declaração
} FuncData;

void func_data_init(FuncData *f);
void func_data_free(FuncData *f);

// Faz uma cópia profunda dos dados de uma função
void func_data_clone(FuncData *dst, const FuncData *src);

#define VEC_decl
#define VEC_name      FuncDataVec
#define VEC_type      FuncData
#define VEC_(name)    func_vec_##name
#define VEC_elem_init func_data_init
#define VEC_elem_free func_data_free
#include "data/vec.h"
