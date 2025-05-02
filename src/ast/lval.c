#include <stddef.h>

#include "fields.h"
#include "memory.h"
#include "ast/core.h"
#include "sym/core.h"
#include "ast/lval.h"

// Definição do alocador estilo arena ------------------------------------------

typedef struct lval_region {
    struct lval_region *next;
    size_t count, capacity;
    Lval contents[];
} LvalRegion;

static LvalRegion *lval_region_new(size_t capacity) {
    LvalRegion *r = reallocate(NULL, 1, sizeof(LvalRegion)
            + capacity * sizeof(Lval));
    r->next = NULL;
    r->count = 0;
    r->capacity = capacity;
    return r;
}

static void lval_region_free(LvalRegion *r) {
    free_mem(r);
}

// -----------------------------------------------------------------------------

void lval_arena_init(LvalArena *a) {
    a->first = a->last = NULL;
    a->total_capacity = 0;
}

void lval_arena_free(LvalArena *a) {
    LvalRegion *ptr = a->first, *aux;
    while(ptr != NULL) {
        aux = ptr->next;
        lval_region_free(ptr);
        ptr = aux;
    }
    lval_arena_init(a);
}

#define LVAL_INITIAL_CAP   16
#define LVAL_GROWTH_FACTOR 2

static Lval *lval_new(LvalArena *a, TipoLval tipo) {
    // Verificamos se há memória suficiente para a nova alocação. Caso não
    // haja, alocamos uma nova região ao final da lista encadeada
    if(a->last == NULL || a->last->count + 1 > a->last->capacity) {
        size_t new_cap = (a->total_capacity == 0) ? LVAL_INITIAL_CAP
            : (LVAL_GROWTH_FACTOR - 1) * a->total_capacity;
        LvalRegion *r = lval_region_new(new_cap);

        if(a->last != NULL) {
            a->last->next = r;
            a->last = r;
        } else a->first = a->last = r;
        a->total_capacity += new_cap;
    }
    Lval *val = &a->last->contents[a->last->count++];
    val->tipo = tipo;
    return val;
}

#undef LVAL_INITIAL_CAP
#undef LVAL_GROWTH_FACTOR

// Funções de inicialização ----------------------------------------------------

Lval *lval_symbol_new(Ast *ast, SymbolId sym) {
    Lval *val = lval_new(&ast->lvals, LVAL_symbol);
    val->as.sym = sym;
    return val;
}

Lval *lval_arr_position_new(Ast *ast, Lval *arr, Expr *index) {
    Lval *val = lval_new(&ast->lvals, LVAL_arr_position);
    val->as.arr_position.arr = arr;
    val->as.arr_position.index = index;
    return val;
}

Lval *lval_field_access_new(Ast *ast, Lval *estrutura, Tipo estrut_tipo,
        FieldId f) {
    Lval *val = lval_new(&ast->lvals, LVAL_field_access);
    val->as.field_access.estrutura = estrutura;
    val->as.field_access.estrut_tipo = estrut_tipo;
    val->as.field_access.field = f;
    return val;
}
