#include "tipos.h"
#include "memory.h"
#include <stdint.h>

// Região de memória para tipos vetoriais
typedef struct tvr {
    struct tvr *next;
    size_t count, capacity;
    TipoVetor contents[];
} TipoVetorRegion;

// Aloca uma nova região vazia com a capacidade especificada
static TipoVetorRegion *region_new(size_t capacity) {
    TipoVetorRegion *r = reallocate(NULL, 1, sizeof(TipoVetorRegion)
            + capacity * sizeof(TipoVetor)); // alocação do vetor de conteúdos
    r->next = NULL;
    r->count = 0;
    r->capacity = capacity;
    return r;
}

// Desaloca uma região
static void region_free(TipoVetorRegion *r) {
    free_mem(r);
}

void tipo_arena_init(TipoArena *a) {
    a->first = a->last = NULL;
    a->total_capacity = 0;
}

void tipo_arena_free(TipoArena *a) {
    // Percorremos a lista encadeada desalocando cada região
    TipoVetorRegion *ptr = a->first, *aux;
    while(ptr != NULL) {
        aux = ptr->next;
        region_free(ptr);
        ptr = aux;
    }
    tipo_arena_init(a);
}

#define INITIAL_CAP   16
#define GROWTH_FACTOR 2

Tipo tipo_vetor_new(TipoArena *a, Tipo interno, int64_t tam) {
    if(a->last == NULL || a->last->count + 1 > a->last->capacity) {
        // Se não há espaço livre na última região, a arena precisa de mais
        // espaço. Alocamos uma nova região para aumentar a capacidade
        size_t cap = (a->total_capacity == 0) ? INITIAL_CAP
            : (GROWTH_FACTOR - 1) * a->total_capacity;
        TipoVetorRegion *region = region_new(cap);

        // Adicionamos a nova região ao final da lista
        if(a->last == NULL) {
            a->first = a->last = region; // lista vazia
        } else {
            a->last->next = region;
            a->last = region;
        }
        a->total_capacity += cap; // capacidade total aumentou
    }
    TipoVetor *t = &a->last->contents[a->last->count++];
    t->interno = interno;
    t->tam = tam;
    return (Tipo){ .cat = CAT_vetor, .as.vetor = t };
}

#undef INITIAL_CAP
#undef GROWTH_FACTOR
