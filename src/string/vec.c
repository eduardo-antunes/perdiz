#include <stddef.h>
#include "memory.h"

#include "string/vec.h"
#include "string/view.h"

void string_vec_init(StringVec *vec) {
    vec->contents = NULL;
    vec->count = vec->capacity = 0;
}

void string_vec_free(StringVec *vec) {
    free_mem(vec->contents);
    string_vec_init(vec);
}

#define INITIAL_CAP   8
#define GROWTH_FACTOR 2

void string_vec_push(StringVec *vec, StringView sv) {
    if(vec->count + 1 > vec->capacity) {
        size_t cap = (vec->capacity == 0) ? INITIAL_CAP
            : vec->capacity * GROWTH_FACTOR;
        vec->contents = reallocate(vec->contents, cap, sizeof(StringView));
        vec->capacity = cap;
    }
    vec->contents[vec->count++] = sv;
}

#undef INITIAL_CAP
#undef GROWTH_FACTOR
