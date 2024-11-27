#pragma once

#include <stddef.h>

// Vector dinâmico de ponteiros; usado para gerenciar estruturas genéricas
// alocadas no heap. Ele assume a propriedade de memória de seus elementos

typedef struct {
    void **contents;
    size_t count, capacity;
} GenericVec;

typedef int (*CompareFn)(const void *, const void *);

// Interface -------------------------------------------------------------------

void generic_vec_init(GenericVec *vec);

void generic_vec_free(GenericVec *vec);

// Insere um novo elemento no final, assumindo propriedade de sua memória
void generic_vec_push(GenericVec *vec, void *ptr);

// Retorna o elemento no final
void *generic_vec_peek(const GenericVec *vec);

// Retorna o elemento no i-ésimo índice
void *generic_vec_get(const GenericVec *vec, int i);

// Remove o elemento final
void generic_vec_pop(GenericVec *vec);

// Retorna o tamanho do vetor
size_t generic_vec_size(const GenericVec *vec);

// Ordena os elementos do vetor
void generic_vec_sort(const GenericVec *vec, CompareFn compare);
