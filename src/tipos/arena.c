#include "iter.h"
#include "tipos.h"
#include "fields.h"
#include "string/view.h"

#include "memory.h"
#include <stddef.h>
#include <stdint.h>

// Região de memória para tipos vetoriais
typedef struct tvr {
    struct tvr *next;
    size_t count, capacity;
    TipoVetor contents[];
} TipoVetorRegion;

// Aloca uma nova região vazia com a capacidade especificada
static TipoVetorRegion *vetor_region_new(size_t capacity) {
    TipoVetorRegion *r = reallocate(NULL, 1, sizeof(TipoVetorRegion)
            + capacity * sizeof(TipoVetor)); // alocação do vetor de conteúdos
    r->next = NULL;
    r->count = 0;
    r->capacity = capacity;
    return r;
}

// Desaloca uma região
static void vetor_region_free(TipoVetorRegion *r) {
    free_mem(r);
}

static void vetor_arena_init(VetorArena *a) {
    a->first = a->last = NULL;
    a->total_capacity = 0;
}

static void vetor_arena_free(VetorArena *a) {
    // Percorremos a lista encadeada desalocando cada região
    TipoVetorRegion *ptr = a->first, *aux;
    while(ptr != NULL) {
        aux = ptr->next;
        vetor_region_free(ptr);
        ptr = aux;
    }
    vetor_arena_init(a);
}

#define INITIAL_CAP   8
#define GROWTH_FACTOR 2

static Tipo vetor_new(VetorArena *a, Tipo interno, int64_t tam) {
    if(a->last == NULL || a->last->count + 1 > a->last->capacity) {
        // Se não há espaço livre na última região, a arena precisa de mais
        // espaço. Alocamos uma nova região para aumentar a capacidade
        size_t cap = (a->total_capacity == 0) ? INITIAL_CAP
            : (GROWTH_FACTOR - 1) * a->total_capacity;
        TipoVetorRegion *r = vetor_region_new(cap);

        // Adicionamos a nova região ao final da lista
        if(a->last != NULL) {
            a->last->next = r;
            a->last = r;
        } else a->first = a->last = r;
        a->total_capacity += cap; // capacidade total aumentou
    }
    TipoVetor *t = &a->last->contents[a->last->count++];
    t->interno = interno;
    t->tam = tam;
    return (Tipo){ .cat = CAT_vetor, .as.vetor = t };
}

#undef INITIAL_CAP
#undef GROWTH_FACTOR

// -----------------------------------------------------------------------------

// Região de memória para tipos estrutura
typedef struct t_est {
    struct t_est *next;
    size_t count, capacity;
    TipoEstrutura contents[];
} TipoEstruturaRegion;

// Aloca uma nova região vazia com a capacidade especificada
static TipoEstruturaRegion *estrutura_region_new(size_t capacity) {
    TipoEstruturaRegion *r = reallocate(NULL, 1, sizeof(TipoEstruturaRegion)
            + capacity * sizeof(TipoEstrutura));
    r->next = NULL;
    r->count = 0;
    r->capacity = capacity;
    return r;
}

// Desaloca uma região
static void estrutura_region_free(TipoEstruturaRegion *r) {
    for(size_t i = 0; i < r->count; ++i)
        fields_free(&r->contents[i].fields);
    free_mem(r);
}

static void estrutura_arena_init(EstruturaArena *a) {
    a->first = a->last = NULL;
    a->total_capacity = 0;
}

static void estrutura_arena_free(EstruturaArena *a) {
    // Percorremos a lista encadeada desalocando cada região
    TipoEstruturaRegion *ptr = a->first, *aux;
    while(ptr != NULL) {
        aux = ptr->next;
        estrutura_region_free(ptr);
        ptr = aux;
    }
    estrutura_arena_init(a);
}

#define INITIAL_CAP   8
#define GROWTH_FACTOR 2

static Tipo estrutura_new(EstruturaArena *a, StringView name) {
    if(a->last == NULL || a->last->count + 1 > a->last->capacity) {
        // Se não há espaço livre na última região, a arena precisa de mais
        // espaço. Alocamos uma nova região para aumentar a capacidade
        size_t cap = (a->total_capacity == 0) ? INITIAL_CAP
            : (GROWTH_FACTOR - 1) * a->total_capacity;
        TipoEstruturaRegion *region = estrutura_region_new(cap);

        // Adicionamos a nova região ao final da lista
        if(a->last != NULL) {
            a->last->next = region;
            a->last = region;
        } else a->first = a->last = region;
        a->total_capacity += cap; // capacidade total aumentou
    }
    TipoEstrutura *t = &a->last->contents[a->last->count++];
    t->name = name;
    fields_init(&t->fields);
    return (Tipo){ .cat = CAT_estrut, .as.estrutura = t };
}

#undef INITIAL_CAP
#undef GROWTH_FACTOR

// -----------------------------------------------------------------------------

void tipo_arena_init(TipoArena *a) {
    vetor_arena_init(&a->vetores);
    estrutura_arena_init(&a->estruturas);
}

void tipo_arena_free(TipoArena *a) {
    vetor_arena_free(&a->vetores);
    estrutura_arena_free(&a->estruturas);
}

Tipo tipo_vetor_new(TipoArena *a, Tipo interno, int64_t tam) {
    return vetor_new(&a->vetores, interno, tam);
}

Tipo tipo_estrutura_new(TipoArena *a, StringView name) {
    return estrutura_new(&a->estruturas, name);
}

// -----------------------------------------------------------------------------

const TipoVetor *tipo_vetor_next(const TipoArena *a, Iter *iter) {
    const VetorArena *v = &a->vetores;
    if(v->first == NULL) return NULL;
    if(iter->current_region == NULL) {
        // Requisição do primeiro item
        iter->current_region = v->first;
        iter->i = 0;
    }
    // NOTA aqui assumimos que todos os valores são válidos. Com uso correto
    // da lógica de iteração, essa suposição será sempre verdadeira
    TipoVetorRegion *region = iter->current_region;
    TipoVetor *res = &region->contents[iter->i];

    // Avanço da iteração
    if(iter->i == region->count - 1) {
        iter->i = 0;
        // Se a região for a última, iterador será decidamente nulo
        iter->current_region = region->next;
    } else iter->i += 1;
    return res;
}

const TipoEstrutura *tipo_estrutura_next(const TipoArena *a, Iter *iter) {
    const EstruturaArena *e = &a->estruturas;
    if(e->first == NULL) return NULL;
    if(iter->current_region == NULL) {
        // Requisição do primeiro item
        iter->current_region = e->first;
        iter->i = 0;
    }
    TipoEstruturaRegion *region = iter->current_region;
    TipoEstrutura *res = &region->contents[iter->i];

    // Avanço da iteração
    if(iter->i == region->count - 1) {
        iter->i = 0;
        // Se a região for a última, iterador será decidamente nulo
        iter->current_region = region->next;
    } else iter->i += 1;
    return res;
}
