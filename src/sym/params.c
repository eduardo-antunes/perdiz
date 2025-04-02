#include <stddef.h>
#include <stdbool.h>
#include <stdio.h>

#include "string/repo.h"
#include "tipos.h"
#include "memory.h"

#include "string/view.h"
#include "sym/params.h"

typedef struct param_bind {
    StringView name;
    Tipo tipo;
    bool ref;
} ParamBind;

void params_init(Params *params) {
    params->contents = NULL;
    params->count = params->capacity = 0;
}

void params_free(Params *params) {
    free_mem(params->contents);
    params_init(params);
}

#define INITIAL_CAP   8
#define GROWTH_FACTOR 2

void params_push(Params *params, StringView name, Tipo tipo, bool ref) {
    if(params->count + 1 > params->capacity) {
        size_t cap = (params->capacity == 0) ?
            INITIAL_CAP : params->capacity * GROWTH_FACTOR;
        params->contents = reallocate(params->contents, cap, sizeof(ParamBind));
        params->capacity = cap;
    }
    ParamBind *bind = &params->contents[params->count++];
    bind->name = name;
    bind->tipo = tipo;
    bind->ref = ref;
}

#undef INITIAL_CAP
#undef GROWTH_FACTOR

bool params_is_ref(const Params *params, int pos) {
    // Seria melhor ter um retorno de erro mais apropriado
    if(pos >= params->count) return false;
    return params->contents[pos].ref;
}

Tipo params_get_tipo(const Params *params, int pos) {
    if(pos >= params->count) return TIPO_INVAL;
    return params->contents[pos].tipo;
}

int params_get_pos(const Params *params, StringView name) {
    for(int i = 0; i < params->count; ++i)
        if(sv_interned_equals(params->contents[i].name, name))
            return i;
    return -1; // não existe parâmetro com esse nome
}

void params_print(const Params *params) {
    for(size_t i = 0; i < params->count; ++i) {
        if(i != 0) printf(", ");
        printf(SV_FMT " ", SV_ARG(params->contents[i].name));
        if(params->contents[i].ref) printf("&");
        tipo_print(stdout, params->contents[i].tipo);
    }
}

// -----------------------------------------------------------------------------

typedef struct params_region {
    struct params_region *next;
    size_t count, capacity;
    Params contents[];
} ParamsRegion;

static ParamsRegion *params_region_new(size_t capacity) {
    ParamsRegion *r = reallocate(NULL, 1, sizeof(ParamsRegion)
            + capacity * sizeof(Params));
    r->next = NULL;
    r->count = 0;
    r->capacity = capacity;
    return r;
}

static void params_region_free(ParamsRegion *r) {
    for(size_t i = 0; i < r->count; ++i)
        params_free(&r->contents[i]);
    free_mem(r);
}

void params_arena_init(ParamsArena *p) {
    p->first = p->last = NULL;
    p->total_capacity = 0;
}

void params_arena_free(ParamsArena *p) {
    ParamsRegion *ptr = p->first, *aux;
    while(ptr != NULL) {
        aux = ptr->next;
        params_region_free(ptr);
        ptr = aux;
    }
    params_arena_init(p);
}

#define INITIAL_CAP   8
#define GROWTH_FACTOR 2

Params *params_arena_new(ParamsArena *p) {
    // Verificamos se há memória suficiente para a nova alocação. Caso não
    // haja, alocamos uma nova região ao final da lista encadeada
    if(p->last == NULL || p->last->count + 1 > p->last->capacity) {
        size_t new_cap = (p->total_capacity == 0) ? INITIAL_CAP
            : (GROWTH_FACTOR - 1) * p->total_capacity;
        ParamsRegion *r = params_region_new(new_cap);

        if(p->last != NULL) {
            p->last->next = r;
            p->last = r;
        } else p->first = p->last = r;
        p->total_capacity += new_cap;
    }
    // Alocamos o novo vetor genérico do final da última região
    Params *params = &p->last->contents[p->last->count++];
    params_init(params);
    return params;
}

#undef INITIAL_CAP
#undef GROWTH_FACTOR
