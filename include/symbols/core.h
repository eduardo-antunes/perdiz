#pragma once

// Definições gerais relacionadas a símbolos e resolução de nomes

#include <stddef.h>
#include <inttypes.h>

#include "valor.h"
#include "tipos/core.h"
#include "strings/view.h"

#include "symbols/params.h"

typedef int64_t SymbolId;
#define SYM_FMT "%" PRId64
#define NO_SYMBOL (SymbolId)(-1)

typedef struct {
    struct sym *contents;
    ParamsArena params_arena; // para parâmetros de funções
    int64_t count, capacity;
} SymTable;

void sym_table_init(SymTable *table);

void sym_table_free(SymTable *table);

// Insere um novo símbolo de variável ou constante, retornando seu ID na tabela
SymbolId sym_table_push(SymTable *table, StringView name,
        Tipo tipo, Valor const_val);

// Insere um novo símbolo de função, retornando seu ID na tabela
// Apenas o nome deve ser dado. Os parâmetros devem ser incluídos
// posteriormente, usando o retorno de sym_table_get_func_params.
// Já o tipo de retorno deve ser definido com sym_table_set_func_return
SymbolId sym_table_push_func(SymTable *table, StringView name);

// Checa se o símbolo é uma função
bool sym_table_is_func(SymTable *table, SymbolId id);

// Imprime a tabela de símbolos de maneira legível
void sym_table_print(const SymTable *table);

// Operações sobre símbolos comuns (variáveis e constantes) --------------------

StringView sym_table_get_name(const SymTable *table, SymbolId id);

Tipo sym_table_get_tipo(const SymTable *table, SymbolId id);

Valor sym_table_get_const(const SymTable *table, SymbolId id);

// Operações sobre símbolos de funções -----------------------------------------

Params *sym_table_get_func_params(SymTable *table, SymbolId func_id);

bool sym_table_set_func_return(SymTable *table, SymbolId func_id,
        Tipo tipo_retorno);
