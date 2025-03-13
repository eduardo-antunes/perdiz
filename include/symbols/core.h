#pragma once

// Definições gerais relacionadas a símbolos e resolução de nomes

#include <stddef.h>
#include <inttypes.h>

#include "valor.h"
#include "tipos/core.h"
#include "strings/view.h"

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
SymbolId sym_table_push(SymTable *table, StringView name,
        Tipo tipo, Valor const_val);

// Retorna o nome de um símbolo dado seu ID
StringView sym_table_get_name(const SymTable *table, SymbolId id);

// Retorna o tipo de um símbolo dado seu ID
Tipo sym_table_get_tipo(const SymTable *table, SymbolId id);

// Retorna o valor constante de um símbolo dado seu ID
Valor sym_table_get_const(const SymTable *table, SymbolId id);

// Imprime a tabela de símbolos de maneira legível
void sym_table_print(const SymTable *table);
