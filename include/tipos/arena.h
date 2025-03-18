#pragma once

// Alocador estilo arena para tipos compostos (apenas vetor no momento)

#include <stdint.h>
#include "tipos/core.h"

typedef struct tipo_reg TipoVetorRegion;

// Lista encadeada de regiões
typedef struct {
    size_t total_capacity;
    TipoVetorRegion *first, *last;
} TipoArena;

void tipo_arena_init(TipoArena *a);

void tipo_arena_free(TipoArena *a);

// Aloca um novo tipo vetorial, inicializa-o e retorna-o como parte de uma
// representação completa de um tipo. O tamanho está estaticamente determinado
Tipo tipo_vetor_estatico_new(TipoArena *a, Tipo tipo_interno, size_t tamanho);

// Aloca um novo tipo vetorial, dinâmico (incompleto)
Tipo tipo_vetor_dinamico_new(TipoArena *a, Tipo tipo_interno);
