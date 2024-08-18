#ifndef RASCUNHO_TABLE_H
#define RASCUNHO_TABLE_H

// Tabela de símbolos com informações sobre variáveis e constantes de um programa

#include "tipos.h"
#include "symbols.h"
#include <unordered_map>

// Informação contida em cada entrada da tabela
struct TableInfo {
    Tipo tipo;
};

// Tabela em si; os símbolos são os índices. Possivelmente, no futuro, teria
// que ser usada uma tabela hash ou similar, mas um vetor agora é suficiente
using SymbolTable = std::unordered_map<symbol_t, TableInfo>;

// Imprime a tabela de símbolos de uma forma legível
void table_print(const SymbolTable &table, const StringInterner &interner);

#endif // RASCUNHO_TABLE_H
