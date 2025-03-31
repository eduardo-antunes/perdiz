#pragma once

#include <stddef.h>
#include "diag/core.h"

// Vetor dinâmico de diagnósticos
typedef struct diag_vec {
    Diagnostic *contents;
    size_t count, capacity;
} DiagVec;

void diag_vec_init(DiagVec *vec);
void diag_vec_free(DiagVec *vec);
size_t diag_vec_size(DiagVec *vec);

// Adiciona um diagnóstico qualquer ao vetor, com seus atributos básicos,
// retornando um ponteiro para que os demais campos sejam inicializados
Diagnostic *diag_push(DiagVec *vec, Loc loc, Severity sev, TipoDiag tipo);

// Ordena os diagnósticos do vetor pela sua localização
void diag_vec_sort(const DiagVec *vec);
