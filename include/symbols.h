#ifndef RASCUNHO_SYMBOLS_H
#define RASCUNHO_SYMBOLS_H

// Define o sistema de internalização de strings. Um sistema desse tipo fornece
// uma representação única para cada string baseada no seu conteúdo, e permite
// o acesso ao conteúdo por meio dessa representação (lookup bidirecional)

#include <cstdint>
#include <unordered_map>
#include <string_view>
#include <string>
#include <vector>

typedef uint32_t Symbol;

class StringIntern {
public:
    // Fornece o símbolo para uma string, internalizando-a caso necessário
    Symbol get_symbol(std::string_view str);

    // Fornece a string para o símbolo dado
    std::string_view get_string(Symbol sym) {
        return std::string_view(strings.at(sym));
    }

private:
    std::unordered_map<std::string_view, Symbol> symbols;
    std::vector<std::string> strings;
};

#endif // RASCUNHO_SYMBOLS_H
