#include <stdexcept>
#include <string_view>

#include "symbols.h"

using std::string_view;

// Fornece o símbolo para uma string, internalizando-a caso necessário
Symbol StringIntern::get_symbol(string_view str) {
    try {
        // Símbolo pré-existente encontrado
        return symbols.at(str);
    } catch(std::out_of_range const &) {
        // Internalização de uma nova string
        Symbol sym = strings.size();
        strings.push_back(std::string(str));
        symbols[str] = sym;
        return sym;
    }
}
