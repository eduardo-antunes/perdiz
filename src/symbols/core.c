#include "memory.h"

#include "tipos/core.h"
#include "strings/core.h"
#include "symbols/core.h"

// Um símbolo pode ser descrito por seu nome e seu tipo. No entanto, dois
// símbolos podem ser iguais em ambos os aspectos e serem ainda distintos, o
// que é traduzido em IDs diferentes
typedef struct sym {
    const StringView *name; // internalizado
    Tipo tipo;
} Symbol;

// Inicializa um símbolo
static void sym_init(Symbol *sym, const StringView *name, Tipo tipo) {
    sym->name = name;
    sym->tipo = tipo;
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

SymbolId sym_table_push(SymTable *table, const StringView *name, Tipo tipo) {
    if(table->count + 1 > table->capacity) {
        size_t cap = (table->capacity == 0) ?
            INITIAL_CAP : table->capacity * GROWTH_FACTOR;
        table->contents = reallocate(table->contents, cap, sizeof(Symbol));
        table->capacity = cap;
    }
    SymbolId id = table->count++;
    sym_init(&table->contents[id], name, tipo);
    return id;
}

#undef INITIAL_CAP
#undef GROWTH_FACTOR

// Retorna o nome de um símbolo dado seu ID
const StringView *sym_table_get_name(const SymTable *table, SymbolId id) {
    if(id < 0 || id >= table->count) return NULL;
    return table->contents[id].name;
}

// Retorna o tipo de um símbolo dado seu ID
Tipo sym_table_get_tipo(const SymTable *table, SymbolId id) {
    if(id < 0 || id >= table->count) return TIPO_INVALIDO;
    return table->contents[id].tipo;
}
