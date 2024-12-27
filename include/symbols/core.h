#pragma once

// Definições gerais relacionadas a símbolos e resolução de nomes

#include <stddef.h>
#include <inttypes.h>

#include "tipos/core.h"
#include "strings/core.h"

typedef struct sym Symbol;
typedef int64_t SymbolId;
#define SYM_FMT "%" PRId64

#define NO_SYMBOL (SymbolId)(-1)

typedef struct {
    Symbol *contents;
    int64_t count, capacity;
} SymTable;

void sym_table_init(SymTable *table);

void sym_table_free(SymTable *table);

// Insere um novo símbolo, retornando seu ID na tabela
SymbolId sym_table_push(SymTable *table, const StringView *name, Tipo tipo);

// Retorna o nome de um símbolo dado seu ID
const StringView *sym_table_get_name(const SymTable *table, SymbolId id);

// Retorna o tipo de um símbolo dado seu ID
Tipo sym_table_get_tipo(const SymTable *table, SymbolId id);
