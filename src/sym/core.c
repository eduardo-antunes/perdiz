#include <stdio.h>
#include <stdbool.h>
#include <inttypes.h>

#include "fields.h"
#include "tipos.h"
#include "valor.h"
#include "memory.h"

#include "sym/core.h"
#include "sym/params.h"
#include "string/view.h"

typedef struct sym {
    CategoriaSym cat;
    StringView name;
    Tipo tipo;
    union {
        Valor constant;
        Params *func;
    } as;
} Symbol;

void st_init(SymTable *st) {
    st->contents = NULL;
    st->count = st->capacity = 0;
    params_arena_init(&st->params);
}

void st_free(SymTable *st) {
    free_mem(st->contents);
    params_arena_free(&st->params);
    st_init(st);
}

#define INITIAL_CAP   32
#define GROWTH_FACTOR 2

static SymbolId st_push(SymTable *st, CategoriaSym cat, StringView name,
        Tipo tipo) {
    if(st->count + 1 > st->capacity) {
        int64_t cap = (st->capacity == 0) ?
            INITIAL_CAP : st->capacity * GROWTH_FACTOR;
        st->contents = reallocate(st->contents, cap, sizeof(Symbol));
        st->capacity = cap;
    }
    Symbol *sym = &st->contents[st->count];
    sym->cat = cat;
    sym->name = name;
    sym->tipo = tipo;
    return st->count++;
}

#undef INITIAL_CAP
#undef GROWTH_FACTOR

SymbolId st_push_var(SymTable *st, StringView name, Tipo tipo) {
    return st_push(st, SYM_var, name, tipo);
}

SymbolId st_push_ref(SymTable *st, StringView name, Tipo tipo) {
    return st_push(st, SYM_ref, name, tipo);
}

SymbolId st_push_const(SymTable *st, StringView name, Tipo tipo,
        Valor val) {
    SymbolId id = st_push(st, SYM_const, name, tipo);
    st->contents[id].as.constant = val;
    return id;
}

SymbolId st_push_func(SymTable *st, StringView name) {
    SymbolId id = st_push(st, SYM_func, name, tipo_simples_new(TIPO_vazio));
    st->contents[id].as.func = NULL;
    return id;
}

SymbolId st_push_tipo(SymTable *st, StringView name, Tipo tipo) {
    return st_push(st, SYM_tipo, name, tipo);
}

CategoriaSym st_get_categoria(const SymTable *st, SymbolId id) {
    if(id < 0 || id >= st->count) return SYM_var; // erro
    return st->contents[id].cat;
}

void st_print(const SymTable *st) {
    for(SymbolId i = 0; i < st->count; ++i) {
        Symbol *s = &st->contents[i];
        printf("%2" PRId64 " | " SV_FMT ": ", i, SV_ARG(s->name));
        switch(s->cat) {
            case SYM_ref:
                printf("&");
                // fallthrough
            case SYM_var:
            case SYM_const:
                tipo_print(stdout, s->tipo);
                break;
            case SYM_func:
                printf("função (");
                if(s->as.func != NULL)
                    params_print(s->as.func);
                printf(") ");
                tipo_print(stdout, s->tipo);
                break;
            case SYM_tipo:
                // Assume que é uma estrutura (porque é só o que pode ser
                // nesse momento, e talvez para sempre)
                printf("estrutura { ");
                Fields *fs = tipo_estrutura_fields(s->tipo);
                fields_print(fs);
                printf(" }");
        }
        printf("\n");
    }
}

// -----------------------------------------------------------------------------

StringView st_get_name(const SymTable *st, SymbolId id) {
    if(id < 0 || id >= st->count)
        return sv_init(NULL, 0);
    return st->contents[id].name;
}

Tipo st_get_tipo(const SymTable *st, SymbolId id) {
    if(id < 0 || id >= st->count) return TIPO_INVAL;
    return st->contents[id].tipo;
}

void st_set_tipo(SymTable *st, SymbolId id, Tipo tipo) {
    if(id < 0 || id >= st->count) return;
    st->contents[id].tipo = tipo;
}

Valor st_get_const(const SymTable *st, SymbolId id) {
    if(id < 0 || id >= st->count || st->contents[id].cat != SYM_const)
        return VALOR_NULO;
    return st->contents[id].as.constant;
}

Params *st_get_func_params(SymTable *st, SymbolId id) {
    if(id < 0 || id >= st->count || st->contents[id].cat != SYM_func)
        return NULL;
    // Alocamos uma nova lista de parâmetros caso a atual esteja vazia
    Params **p = &st->contents[id].as.func;
    if(*p == NULL) *p = params_arena_new(&st->params);
    return *p;
}
