#include "ast/args.h"
#include "ast/expr.h"
#include "ast/lval.h"
#include "memory.h"
#include <stddef.h>

void args_init(Args *args) {
    args->contents = NULL;
    args->count = args->capacity = 0;
}

void args_free(Args *args) {
    free_mem(args->contents);
    args_init(args);
}

#define INITIAL_CAP   8
#define GROWTH_FACTOR 2

static Arg *args_push(Args *args, bool ref) {
    if(args->count + 1 > args->capacity) {
        size_t cap = (args->capacity == 0) ?
            INITIAL_CAP : args->capacity * GROWTH_FACTOR;
        args->contents = reallocate(args->contents, cap, sizeof(Arg));
        args->capacity = cap;
    }
    Arg *arg = &args->contents[args->count++];
    arg->ref = ref;
    return arg;
}

#undef INITIAL_CAP
#undef GROWTH_FACTOR

void args_push_val(Args *args, Expr *expr) {
    Arg *arg = args_push(args, false);
    arg->as.val = expr;
}

void args_push_ref(Args *args, Lval *lval) {
    Arg *arg = args_push(args, true);
    arg->as.ref = lval;
}

void args_resize(Args *args, size_t capacity) {
    args->contents = reallocate(args->contents, capacity, sizeof(Arg));
    for(size_t i = args->capacity; i < capacity; ++i) {
        args->contents[i].ref = false;
        args->contents[i].as.val = NULL;
    }
    args->capacity = capacity;
}

static Arg *args_set(Args *args, size_t n, bool ref) {
    if(args->capacity <= n) args_resize(args, n + 1);
    if(args->count <= n) args->count = n + 1;
    Arg *arg = &args->contents[n];
    arg->ref = ref;
    return arg;
}

void args_set_val(Args *args, size_t n, Expr *expr) {
    Arg *arg = args_set(args, n, false);
    arg->as.val = expr;
}

void args_set_ref(Args *args, size_t n, Lval *lval) {
    Arg *arg = args_set(args, n, true);
    arg->as.ref = lval;
}

// -----------------------------------------------------------------------------

typedef struct args_region {
    struct args_region *next;
    size_t count, capacity;
    Args contents[];
} ArgsRegion;

static ArgsRegion *args_region_new(size_t capacity) {
    ArgsRegion *r = reallocate(NULL, 1, sizeof(ArgsRegion)
            + capacity * sizeof(Args));
    r->next = NULL;
    r->count = 0;
    r->capacity = capacity;
    return r;
}

static void args_region_free(ArgsRegion *r) {
    for(size_t i = 0; i < r->count; ++i)
        args_free(&r->contents[i]);
    free_mem(r);
}

void args_arena_init(ArgsArena *ar) {
    ar->first = ar->last = NULL;
    ar->total_capacity = 0;
}

void args_arena_free(ArgsArena *ar) {
    ArgsRegion *ptr = ar->first, *aux;
    while(ptr != NULL) {
        aux = ptr->next;
        args_region_free(ptr);
        ptr = aux;
    }
    args_arena_init(ar);
}
#define INITIAL_CAP   8
#define GROWTH_FACTOR 2

Args *args_arena_new(ArgsArena *ar) {
    // Verificamos se há memória suficiente para a nova alocação. Caso não
    // haja, alocamos uma nova região ao final da lista encadeada
    if(ar->last == NULL || ar->last->count + 1 > ar->last->capacity) {
        size_t new_cap = (ar->total_capacity == 0) ? INITIAL_CAP
            : (GROWTH_FACTOR - 1) * ar->total_capacity;
        ArgsRegion *r = args_region_new(new_cap);

        if(ar->last != NULL) {
            ar->last->next = r;
            ar->last = r;
        } else ar->first = ar->last = r;
        ar->total_capacity += new_cap;
    }
    Args *args = &ar->last->contents[ar->last->count++];
    args_init(args);
    return args;
}

#undef INITIAL_CAP
#undef GROWTH_FACTOR
