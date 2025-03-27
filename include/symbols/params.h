#pragma once

// Define uma lista dinâmica de parâmetros, bem como uma arena de tais listas,
// para uso na representação de funções dentro da tabela de símbolos

#include <stddef.h>
#include <stdbool.h>

#include "tipos.h"
#include "strings/view.h"

typedef struct {
    struct param_bind *contents;
    size_t count, capacity;
} Params;

void params_init(Params *params);

void params_free(Params *params);

// Cada parâmetro em uma função é definido por seu nome, tipo, forma de passagem
// (valor ou referência) e posição (definida implicitamente)
void params_push(Params *params, StringView name, Tipo tipo, bool ref);

// Diz se um parâmetro posicional é passado por referência
bool params_is_ref(const Params *params, size_t pos);

// Fornece o tipo correspondente a um parâmetro posicional
Tipo params_get_tipo(const Params *params, size_t pos);

// Imprime a lista de parâmetros de forma legível
void params_print(const Params *params);

// -----------------------------------------------------------------------------

typedef struct {
    struct params_region *first, *last;
    size_t total_capacity;
} ParamsArena;

void params_arena_init(ParamsArena *p);

void params_arena_free(ParamsArena *p);

Params *params_arena_new(ParamsArena *p);
