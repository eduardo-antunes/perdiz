#include <stddef.h>
#include <stdlib.h>

#include "memory.h"
#include "diag/core.h"
#include "diag/vec.h"

void diag_vec_init(DiagVec *vec) {
    vec->contents = NULL;
    vec->count = vec->capacity = 0;
}

void diag_vec_free(DiagVec *vec) {
    free_mem(vec->contents);
    diag_vec_init(vec);
}

size_t diag_vec_size(DiagVec *vec) {
    return vec->count;
}

#define INITIAL_CAP   8
#define GROWTH_FACTOR 2

Diagnostic *diag_push(DiagVec *vec, Loc loc, Severity sev, TipoDiag tipo) {
    if(vec->count + 1 > vec->capacity) {
        size_t cap = (vec->capacity == 0) ? INITIAL_CAP
            : vec->capacity * GROWTH_FACTOR;
        vec->contents = reallocate(vec->contents, cap, sizeof(Diagnostic));
        vec->capacity = cap;
    }
    Diagnostic *d = &vec->contents[vec->count++];
    d->loc = loc;
    d->sev = sev;
    d->tipo = tipo;
    return d;
}

#undef INITIAL_CAP
#undef GROWTH_FACTOR

// Compara diagnósticos por sua localização
static int diag_compare(const void *ptr1, const void *ptr2) {
    const Diagnostic *d1 = ptr1, *d2 = ptr2;
    return loc_compare(d1->loc, d2->loc);
}

void diag_vec_sort(const DiagVec *vec) {
    qsort(vec->contents, vec->count, sizeof(Diagnostic), diag_compare);
}
