#include <string>
#include <string_view>
#include <unordered_map>
#include "symbols.h"

using std::string;
using std::string_view;

// Fornece o símbolo para uma string, internalizando-a caso necessário
symbol_t StringInterner::get_symbol(string_view str) {
    auto entry = symbols.find(str);
    if(entry != symbols.end())
        return entry->second;

    // Uma cópia interna da string é feita e explicitamente referenciada
    // pelas chaves do hash map. Isso garante que as chaves do mapa
    // continuarão válidas durante a vida do internalizador
    symbol_t sym = strings.size();
    strings.push_back(string(str));
    symbols[str] = sym;
    return sym;
}

// Fornece a string para o símbolo dado; assume que o símbolo foi obtido
// com o uso do método get_symbol e é portanto válido
std::string_view StringInterner::get_string(symbol_t sym) const {
    return strings.at(sym);
}
