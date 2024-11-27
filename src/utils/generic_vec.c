#include <assert.h>
#include <stdlib.h>

#include "utils/memory.h"
#include "utils/generic_vec.h"

#define INITIAL_CAP   8
#define GROWTH_FACTOR 2

void generic_vec_init(GenericVec *vec) {
    vec->contents = NULL;
    vec->count = vec->capacity = 0;
}

void generic_vec_free(GenericVec *vec) {
    for(int i = 0; i < vec->count; ++i)
        free_mem(vec->contents[i]);
    generic_vec_init(vec);
}

void generic_vec_push(GenericVec *vec, void *ptr) {
    if(vec->count + 1 > vec->capacity) {
        size_t cap = (vec->capacity == 0) ?
            INITIAL_CAP : vec->capacity * GROWTH_FACTOR;
        vec->contents = reallocate(vec->contents, cap, sizeof(void*));
        vec->capacity = cap;
    }
    vec->contents[vec->count++] = ptr;
}

#undef INITIAL_CAP
#undef GROWTH_FACTOR

void *generic_vec_peek(const GenericVec *vec) {
    return vec->contents[vec->count - 1];
}

void *generic_vec_get(const GenericVec *vec, int i) {
    assert(i >= 0 && i < vec->count && "[?] IndexOutOfBoundsException");
    return vec->contents[i];
}

void generic_vec_pop(GenericVec *vec) {
    vec->count -= 1;
    // Desaloca a posição liberada do vetor
    free_mem(vec->contents[vec->count]);
}

size_t generic_vec_size(const GenericVec *vec) {
    return vec->count;
}

void generic_vec_sort(const GenericVec *vec, CompareFn compare) {
    qsort(vec->contents, vec->count, sizeof(void*), compare);
}
