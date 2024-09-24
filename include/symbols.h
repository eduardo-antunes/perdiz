#ifndef RASCUNHO_SYMBOLS_H
#define RASCUNHO_SYMBOLS_H

// Símbolos é um termo genérico que se refere às variáveis, constantes e funções
// em um programa. Dentro do compilador, cada símbolo possui um identificador
// numérico único. A tabela de símbolos associa tais identificadores aos
// metadados de cada símbolo: nome, tipo, etc.

#include "str.h"
#include "tipos.h"

#include <vector>
#include <unordered_map>

// Identificador numérico único de cada símbolo
using SymbolId = int;

// Constante que indica erros em operações do namespace
constexpr SymbolId BAD_SYMBOL = static_cast<SymbolId>(-1);

// Metadados de cada símbolo na tabela
struct SymbolData {
    StringId name;
    Tipo tipo;
};

// Tabela de símbolos
using SymbolTable = std::vector<SymbolData>;

// Imprime a tabela de símbolos de maneira legível
void table_print(const SymbolTable &table, const StringRepo &names);

// O espaço de identificação (namespace) representa todas as associações entre
// nomes e símbolos presentes no programa em um dado ponto. Ele consiste em uma
// pilha de escopos, cada um com um conjunto independente de tais associações.
// Ao resolver um nome, a associção mais próxima do topo da pilha é a que vale,
// de acordo com as regras do escopo léxico. NOTE que os nomes são representados
// por instâncias de StringId, i.e. strings internalizadas.

class NameSpace {
public:
    NameSpace();
    void init_scope(); // inicia um novo escopo
    void del_scope();  // descarta o escopo atual

    // Resolve um nome, associando-o ao símbolo correspondente
    SymbolId resolve(StringId name) const;

    // Resolve um nome considerando apenas o escopo atual (local)
    SymbolId resolve_local(StringId name) const;

    // Adiciona um nome ao escopo atual, retornando seu ID de símbolo
    SymbolId declare_name(StringId name);

private:
    int depth_;     // profundidade de aninhamento atual
    SymbolId next_; // ID do próximo símbolo

    // Pilha de tabelas hash, representa os escopos, associando nomes a símbolos
    std::vector<std::unordered_map<StringId, SymbolId>> scopes_;
};

#endif // RASCUNHO_SYMBOLS_H
