#include <stddef.h>

#include "memory.h"
#include "utils/vec.h"

void generic_vec_init(GenericVec *vec) {
    vec->contents = NULL;
    vec->count = vec->capacity = 0;
}

void generic_vec_free(GenericVec *vec) {
    free_mem(vec->contents);
    generic_vec_init(vec);
}

#define INITIAL_CAP   16
#define GROWTH_FACTOR 2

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
