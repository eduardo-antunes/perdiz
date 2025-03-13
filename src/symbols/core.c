#include "memory.h"

#include "valor.h"
#include "tipos/core.h"
#include "strings/view.h"
#include "symbols/core.h"

// Um símbolo pode ser descrito por seu nome e seu tipo. No entanto, dois
// símbolos podem ser iguais em ambos os aspectos e serem ainda distintos, o
// que é traduzido em IDs diferentes
typedef struct sym {
    StringView name;
    Valor const_val;
    Tipo tipo;
} Symbol;

// Inicializa um símbolo
static void sym_init(Symbol *sym, StringView name, Tipo tipo, Valor const_val) {
    sym->name = name;
    sym->tipo = tipo;
    sym->const_val = const_val;
}

#define INITIAL_CAP   32
#define GROWTH_FACTOR 2

void sym_table_init(SymTable *table) {
    table->contents = NULL;
    table->count = table->capacity = 0;
}

void sym_table_free(SymTable *table) {
    free_mem(table->contents);
    sym_table_init(table);
}

SymbolId sym_table_push(SymTable *table, StringView name,
        Tipo tipo, Valor const_val) {
    if(table->count + 1 > table->capacity) {
        int64_t cap = (table->capacity == 0) ?
            INITIAL_CAP : table->capacity * GROWTH_FACTOR;
        table->contents = reallocate(table->contents, cap, sizeof(Symbol));
        table->capacity = cap;
    }
    SymbolId id = table->count++;
    sym_init(&table->contents[id], name, tipo, const_val);
    return id;
}

#undef INITIAL_CAP
#undef GROWTH_FACTOR

// Retorna o nome de um símbolo dado seu ID
StringView sym_table_get_name(const SymTable *table, SymbolId id) {
    if(id < 0 || id >= table->count) return string_view_from_parts(NULL, 0);
    return table->contents[id].name;
}

Tipo sym_table_get_tipo(const SymTable *table, SymbolId id) {
    if(id < 0 || id >= table->count) return TIPO_INVAL;
    return table->contents[id].tipo;
}

Valor sym_table_get_const(const SymTable *table, SymbolId id) {
    if(id < 0 || id >= table->count) return VALOR_NULO;
    return table->contents[id].const_val;
}

void sym_table_print(const SymTable *table) {
    for(SymbolId sym = 0; sym < table->count; ++sym) {
        Tipo tipo = sym_table_get_tipo(table, sym);
        StringView name = sym_table_get_name(table, sym);
        printf(SYM_FMT ": ", sym);
        tipo_fprint(stdout, tipo);
        printf("\t'" STR_VIEW_FMT "'\n", STR_VIEW_ARG(name));
    }
}
