#include <stddef.h>
#include <string.h>

#include "utils/memory.h"
#include "string/view.h"
#include "string/arena.h"

typedef struct string_region {
    struct string_region *next;
    int count, capacity;
    char contents[];
} StringRegion;

static StringRegion *string_region_new(int cap) {
    StringRegion *r = get_mem(sizeof(StringRegion)
            + cap * sizeof(char)); // membro vetorial flexível
    r->count = 0;
    r->capacity = cap;
    r->next = NULL;
    return r;
}

// -----------------------------------------------------------------------------

void string_arena_init(StringArena *ar) {
    ar->first = ar->last = NULL;
    ar->capacity = 0;
}

void string_arena_free(StringArena *ar) {
    StringRegion *ptr = ar->first, *aux;
    while(ptr != NULL) {
        aux = ptr->next;
        free_mem(ptr);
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
        if(region->count + src.len + 1 <= region->capacity)
            // Tem espaço nessa! Usamos ela na próxima fase
            break;
        region = region->next;
    }
    if(region == NULL) {
        // Não havia espaço em nenhum região se chegamos aqui. Alocamos uma
        // nova com a capacidade adequada
        int cap = (ar->capacity == 0) ? INITIAL_CAP
            : (GROWTH_FACTOR - 1) * ar->capacity;
        if(cap < src.len + 1) cap = src.len + 1; // garante a alocação
        region = string_region_new(cap);

        if(ar->last != NULL) {
            ar->last->next = region;
            ar->last = region;
        } else ar->first = ar->last = region;
        ar->capacity += cap;
    }
    // Finalmente, encaixamos a string na região selecionada
    char *ptr = &region->contents[region->count];
    memcpy(ptr, src.text, src.len);
    region->count += src.len + 1;

    // O byte nulo é incluso por compatibilidade com a libc
    ptr[src.len] = '\0';
    return sv_init(ptr, src.len);
}

#undef INITIAL_CAP
#undef GROWTH_FACTOR
