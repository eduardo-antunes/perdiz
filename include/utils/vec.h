#pragma once

// Define um vetor dinâmico de ponteiros genéricos

#include <stddef.h>

typedef struct vec {
    void **contents;
    size_t count, capacity;
} GenericVec;

void generic_vec_init(GenericVec *vec);

void generic_vec_free(GenericVec *vec);

void generic_vec_push(GenericVec *vec, void *ptr);
