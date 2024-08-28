#include <string>
#include <string_view>
#include <fmt/core.h>

#include "tipos.h"
#include "table.h"

using fmt::print;
using std::string;
using std::string_view;

// Fornece o símbolo correspondente a um nome caso este já tenha sido
// declarado; do contrário, retorna -1
Symbol SymTable::symbol(string_view name) const {
    auto entrada = symbols_.find(name);
    if(entrada == symbols_.end()) return -1;
    return entrada->second;
}

// Declara uma nova variável/constante
Symbol SymTable::insert(string_view name, Tipo t) {
    // Uma cópia interna da string é feita e explicitamente referenciada
    // pelas chaves do hash map. Isso garante que as chaves do mapa
    // continuarão válidas durante a vida da tabela
    SymData info = { string(name), t };
    int sym = contents_.size();
    contents_.push_back(info);
    symbols_[name] = sym;
    return sym;
}

// Fornece o nome para o símbolo dado
string_view SymTable::name(Symbol sym) const {
    return contents_.at(sym).name;
}

// Imprime os conteúdos da tabela de forma legível, para fins de depuração
void SymTable::debug_print() const {
    decltype(contents_.size()) sym;
    for(sym = 0; sym < contents_.size(); ++sym) {
        auto &[name, tipo] = contents_[sym];
        print("{:3d} | {:10s} | {}\n", sym, name, tipo_text[tipo]);
    }
}
