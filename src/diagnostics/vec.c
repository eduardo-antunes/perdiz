#include <assert.h>
#include <stdlib.h>

#include "diagnostics/vec.h"
#include "diagnostics/core.h"
#include "memory/utils.h"

#define INITIAL_CAP   8
#define GROWTH_FACTOR 2

void diagnostic_vec_init(DiagnosticVec *vec) {
    vec->contents = NULL;
    vec->count = vec->capacity = 0;
}

void diagnostic_vec_free(DiagnosticVec *vec) {
    free_mem(vec->contents);
    diagnostic_vec_init(vec);
}

Diagnostic *diagnostic_vec_push(DiagnosticVec *vec) {
    if(vec->count + 1 > vec->capacity) {
        size_t cap = (vec->capacity == 0) ?
            INITIAL_CAP : vec->capacity * GROWTH_FACTOR;
        vec->contents = reallocate(vec->contents, cap, sizeof(Diagnostic));
        vec->capacity = cap;
    }
    return &vec->contents[vec->count++];
}

#undef INITIAL_CAP
#undef GROWTH_FACTOR

const Diagnostic *diagnostic_vec_get(const DiagnosticVec *vec, size_t i) {
    if(i >= vec->count) return NULL;
    return &vec->contents[i];
}

void diagnostic_vec_pop(DiagnosticVec *vec) {
    vec->count -= 1;
}

size_t diagnostic_vec_size(const DiagnosticVec *vec) {
    return vec->count;
}

// Compara diagnósticos por sua localização
static int compare_diagnostics(const void *ptr1, const void *ptr2) {
    const Diagnostic *d1 = ptr1, *d2 = ptr2;
    return loc_compare(d1->loc, d2->loc);
}

void diagnostic_vec_sort(const DiagnosticVec *vec) {
    qsort(vec->contents, vec->count, sizeof(Diagnostic), compare_diagnostics);
}
