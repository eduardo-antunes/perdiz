#pragma once

#include <stddef.h>
#include <inttypes.h>

#include "tipos.h"
#include "valor.h"

#include "sym/params.h"
#include "string/view.h"

typedef int64_t   SymbolId;
#define SYM_FMT   "%" PRId64
#define NO_SYMBOL (SymbolId)(-1)

typedef enum {
    SYM_var,
    SYM_ref,
    SYM_const,
    SYM_func,
    SYM_tipo,
} CategoriaSym;

typedef struct {
    struct sym *contents;
    ParamsArena params;
    int64_t count, capacity;
} SymTable;

void st_init(SymTable *st);
void st_free(SymTable *st);
void st_print(const SymTable *st);

// Insere uma nova variável na tabela
SymbolId st_push_var(SymTable *st, StringView name, Tipo tipo);

// Insere uma nova referência na tabela
SymbolId st_push_ref(SymTable *st, StringView name, Tipo tipo);

// Insere uma nova constante na tabela
SymbolId st_push_const(SymTable *st, StringView name, Tipo tipo, Valor val);

// Insere uma nova função (com retorno e parâmetros vazios) na tabela
SymbolId st_push_func(SymTable *st, StringView name);

// Insere uma nova declaração de tipo na tabela
SymbolId st_push_tipo(SymTable *st, StringView name, Tipo tipo);

// Retorna a categoria do símbolo
CategoriaSym st_get_categoria(const SymTable *st, SymbolId id);

// -----------------------------------------------------------------------------

StringView st_get_name(const SymTable *st, SymbolId id);

Tipo st_get_tipo(const SymTable *st, SymbolId id);

void st_set_tipo(SymTable *st, SymbolId id, Tipo tipo);

Valor st_get_const(const SymTable *st, SymbolId id);

Params *st_get_func_params(SymTable *st, SymbolId id);
