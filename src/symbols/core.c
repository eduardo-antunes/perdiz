#include "valor.h"
#include "memory.h"
#include "tipos/core.h"
#include "strings/view.h"

#include "symbols/core.h"
#include "symbols/params.h"
#include <stdio.h>

// Um símbolo comum (variável ou constante) pode ser descrito por seu nome e seu
// tipo. Nomes não necessariamente precisam ser únicos. Constantes trazem também
// seu valor no campo const_val (nulo para variáveis).
// Já os símbolos de funções são definidos por seus nomes, tipos de retorno e
// listas de parâmetros
typedef struct sym {
    bool is_func;
    StringView name;
    union {
        struct {
            Tipo tipo;
            Valor const_val;
        } comum;
        struct {
            Tipo retorno;
            Params *parametros;
        } func;
    } as;
} Symbol;

// Inicializa um símbolo comum
static void sym_comum_init(Symbol *sym, StringView name, Tipo tipo,
        Valor const_val) {
    sym->name = name;
    sym->is_func = false;
    sym->as.comum.tipo = tipo;
    sym->as.comum.const_val = const_val;
}

// Inicializa um símbolo de função "vazio"
static void sym_func_init(Symbol *sym, StringView name) {
    sym->name = name;
    sym->is_func = true;
    sym->as.func.retorno = TIPO_INVAL;
    sym->as.func.parametros = NULL;
}

// -----------------------------------------------------------------------------

void sym_table_init(SymTable *table) {
    table->contents = NULL;
    table->count = table->capacity = 0;
    params_arena_init(&table->params_arena);
}

void sym_table_free(SymTable *table) {
    free_mem(table->contents);
    params_arena_free(&table->params_arena);
    sym_table_init(table);
}

#define INITIAL_CAP   32
#define GROWTH_FACTOR 2

static SymbolId new_symbol_id(SymTable *table) {
    if(table->count + 1 > table->capacity) {
        int64_t cap = (table->capacity == 0) ?
            INITIAL_CAP : table->capacity * GROWTH_FACTOR;
        table->contents = reallocate(table->contents, cap, sizeof(Symbol));
        table->capacity = cap;
    }
    return table->count++;
}

SymbolId sym_table_push(SymTable *table, StringView name,
        Tipo tipo, Valor const_val) {
    SymbolId id = new_symbol_id(table);
    sym_comum_init(&table->contents[id], name, tipo, const_val);
    return id;
}

SymbolId sym_table_push_func(SymTable *table, StringView name) {
    SymbolId id = new_symbol_id(table);
    sym_func_init(&table->contents[id], name);
    return id;
}

bool sym_table_is_func(SymTable *table, SymbolId id) {
    if(id < 0 || id >= table->count) return false;
    return table->contents[id].is_func;
}

#undef INITIAL_CAP
#undef GROWTH_FACTOR

void sym_table_print(const SymTable *table) {
    for(SymbolId id = 0; id < table->count; ++id) {
        Symbol *sym_info = &table->contents[id];
        printf("%2" PRId64 ": " STR_VIEW_FMT "\t", id,
                STR_VIEW_ARG(sym_info->name));
        if(!sym_info->is_func) {
            // Para variáveis e constantes, simplesmente imprimimos o tipo
            tipo_fprint(stdout, sym_info->as.comum.tipo);
            printf("\n");
            continue;
        }
        // Para funções, imprimimos os nomes dos parâmetros e seus tipos
        printf("função (");
        params_print(sym_info->as.func.parametros);
        printf(") ");
        tipo_fprint(stdout, sym_info->as.func.retorno);
        printf("\n");
    }
}

// -----------------------------------------------------------------------------

StringView sym_table_get_name(const SymTable *table, SymbolId id) {
    if(id < 0 || id >= table->count)
        return string_view_from_parts(NULL, 0);
    return table->contents[id].name;
}

Tipo sym_table_get_tipo(const SymTable *table, SymbolId id) {
    if(id < 0 || id >= table->count)
        return TIPO_INVAL;
    if(table->contents[id].is_func)
        return table->contents[id].as.func.retorno;
    return table->contents[id].as.comum.tipo;
}

Valor sym_table_get_const(const SymTable *table, SymbolId id) {
    if(id < 0 || id >= table->count || table->contents[id].is_func)
        return VALOR_NULO;
    return table->contents[id].as.comum.const_val;
}

// -----------------------------------------------------------------------------

Params *sym_table_get_func_params(SymTable *table, SymbolId func_id) {
    if(func_id < 0 || func_id >= table->count
            || !table->contents[func_id].is_func)
        return NULL;
    // Alocamos uma nova lista de parâmetros caso a atual esteja vazia
    Params **p = &table->contents[func_id].as.func.parametros;
    if(*p == NULL) *p = params_arena_new(&table->params_arena);
    return *p;
}

bool sym_table_set_func_return(SymTable *table, SymbolId func_id,
        Tipo tipo_retorno) {
    if(func_id < 0 || func_id >= table->count
            || !table->contents[func_id].is_func)
        return false;
    table->contents[func_id].as.func.retorno = tipo_retorno;
    return true;
}
