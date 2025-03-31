#include <stddef.h>
#include <string.h>

#include "memory.h"
#include "string/view.h"
#include "string/arena.h"

typedef struct string_region {
    struct string_region *next;
    size_t count, capacity;
    char contents[];
} StringRegion;

static StringRegion *string_region_new(size_t cap) {
    StringRegion *r = reallocate(NULL, 1, sizeof(StringRegion)
            + cap * sizeof(char)); // alocação dos conteúdos
    r->count = 0;
    r->capacity = cap;
    r->next = NULL;
    return r;
}

static void string_region_free(StringRegion *r) {
    free_mem(r);
}

// -----------------------------------------------------------------------------

void string_arena_init(StringArena *ar) {
    ar->first = ar->last = NULL;
    ar->total_capacity = 0;
}

void string_arena_free(StringArena *ar) {
    StringRegion *ptr = ar->first, *aux;
    while(ptr != NULL) {
        aux = ptr->next;
        string_region_free(ptr);
        ptr = aux;
    }
    string_arena_init(ar);
}

#define INITIAL_CAP   256
#define GROWTH_FACTOR 2

StringView string_arena_alloc(StringArena *ar, StringView src) {
    // Verificamos se há, nas regiões existentes, algum espaço no qual a nova
    // string possa se encaixar. Partimos da primeira para evitar espaços vazios
    StringRegion *region = ar->first;
    while(region != NULL) {
        if(region->count + src.length <= region->capacity)
            // Tem espaço nessa! Usamos ela na próxima fase
            break;
        region = region->next;
    }
    if(region == NULL) {
        // Não havia espaço em nenhum região se chegamos aqui. Alocamos uma
        // nova com a capacidade adequada
        size_t cap = (ar->total_capacity == 0) ? INITIAL_CAP
            : (GROWTH_FACTOR - 1) * ar->total_capacity;
        if(cap < src.length) cap = src.length; // garante a alocação
        region = string_region_new(cap);

        if(ar->last != NULL) {
            ar->last->next = region;
            ar->last = region;
        } else ar->first = ar->last = region;
        ar->total_capacity += cap;
    }
    // Finalmente, encaixamos a string na região selecionada
    char *ptr = &region->contents[region->count];
    memcpy(ptr, src.text, src.length);
    region->count += src.length;
    return sv_init(ptr, src.length);
}

#undef INITIAL_CAP
#undef GROWTH_FACTOR
