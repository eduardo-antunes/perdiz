#pragma once

#include "symbols/core.h"

// Converte o código em uma lista de tokens e os imprime de forma legível
void tokenize(const char *source, const char *filename);

// Imprime a tabela de símbolos de maneira legível
void sym_table_print(const SymTable *table);
