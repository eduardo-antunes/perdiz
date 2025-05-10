#pragma once

// Define uma representação genérica de um iterador sobre listas encadeadas de
// vetores. Pode parecer curiosamente específico, mas as arenas que são
// frequentemente usadas no compilador são todas dessa forma. Arenas que
// precisam ser iteradas devem implementar uma função next que, dada um
// ponteiro para Iter, avance-o para o próximo item e retorne o atual

#include <stddef.h>

typedef struct {
    void *current_region; // ponteiro para o nó atual da lista encadeada
    size_t i; // índice no vetor desse nó
} Iter;

// Iterador nulo inicia a iteração e também indica seu fim
#define ITER_START (Iter){ .current_region = NULL, .i = 0 }
#define ITER_END(it) ((it).current_region == NULL)
