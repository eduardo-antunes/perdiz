#include <fmt/core.h>
#include <string>
#include <string_view>

#include "tipos.h"
#include "table.h"

using std::string;
using std::string_view;

// Fornece o símbolo correspondente a um nome caso este já tenha sido
// declarado; do contrário, retorna -1
int SymbolTable::symbol(string_view name) const {
    auto e = symbols_.find(name);
    if(e == symbols_.end()) return -1;
    return e->second;
}

// Declara uma nova variável/constante
int SymbolTable::insert(string_view name, Tipo t) {
    // Uma cópia interna da string é feita e explicitamente referenciada
    // pelas chaves do hash map. Isso garante que as chaves do mapa
    // continuarão válidas durante a vida da tabela
    SymbolInfo info = {.name = string(name), .tipo = t};
    int sym = contents_.size();
    contents_.push_back(info);
    symbols_[name] = sym;
    return sym;
}

// Fornece o nome para o símbolo dado
string_view SymbolTable::name(int sym) const {
    return contents_.at(sym).name;
}
