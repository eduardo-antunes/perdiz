#pragma once

#include <stddef.h>

// Vetor dinâmico de diagnósticos. Atua como uma espécie de arena

typedef struct diag Diagnostic; // definido em diagnostics/core.h

typedef struct {
    Diagnostic *contents;
    size_t count, capacity;
} DiagnosticVec;

// Interface pública -----------------------------------------------------------

void diagnostic_vec_init(DiagnosticVec *vec);

void diagnostic_vec_free(DiagnosticVec *vec);

// Insere um novo diagnóstico no final, retornando um ponteiro para ele, a fim de
// que seja propriamente inicializado
Diagnostic *diagnostic_vec_push(DiagnosticVec *vec);

// Retorna um ponteiro para o diagnóstico na i-ésima posição
const Diagnostic *diagnostic_vec_get(const DiagnosticVec *vec, size_t i);

// Remove o diagnóstico final
void diagnostic_vec_pop(DiagnosticVec *vec);

// Retorna o tamanho do vetor
size_t diagnostic_vec_size(const DiagnosticVec *vec);

// Ordena os diagnósticos do vetor pela sua localização
void diagnostic_vec_sort(const DiagnosticVec *vec);
