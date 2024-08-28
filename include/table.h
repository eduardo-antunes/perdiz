#ifndef RASCUNHO_TABLE_H
#define RASCUNHO_TABLE_H

#include "tipos.h"
#include <vector>
#include <string>
#include <string_view>
#include <unordered_map>

// Representação de um símbolo declarado
using Symbol = int32_t;

// Metadados associados a cada símbolo
struct SymData {
    std::string name;
    Tipo tipo;
};

// A tabela de símbolos é uma estrutura que descreve cada uma das variáveis e
// constantes (genericamente chamados de símbolos) em um programa. Implementa
// internalização de strings
class SymTable {
public:
    // Fornece o símbolo correspondente a um nome caso este já tenha sido
    // declarado; do contrário, retorna -1
    Symbol symbol(std::string_view name) const;

    // Fornece o nome para o símbolo dado
    std::string_view name(Symbol sym) const;

    // Declara uma nova variável/constante
    Symbol insert(std::string_view name, Tipo t);

    // Imprime os conteúdos da tabela de forma legível, para fins de depuração
    void debug_print() const;

private:
    std::vector<SymData> contents_;
    // Lookup de símbolos (índices) pelo nome
    std::unordered_map<std::string_view, int> symbols_;
};

#endif // RASCUNHO_TABLE_H
