#ifndef RASCUNHO_SYMBOLS_H
#define RASCUNHO_SYMBOLS_H

#include <vector>
#include <string>
#include <string_view>
#include <unordered_map>
#include <cstdint>

using symbol_t = uint32_t; // inteiro que representa uma string única

// Define o sistema de internalização de strings. Um sistema desse tipo fornece
// uma representação única para cada string baseada no seu conteúdo, e permite
// o acesso ao conteúdo por meio dessa representação (lookup bidirecional).
class StringInterner {
public:
    // Fornece o símbolo para uma string, internalizando-a caso necessário
    symbol_t get_symbol(std::string_view str);

    // Fornece a string para o símbolo dado; assume que o símbolo foi obtido
    // com o uso do método get_symbol e é portanto válido
    std::string_view get_string(symbol_t sym) const;

    // Exibe os símbolos na tabela de forma legível, para fins de debugging
    void pretty_print() const;

private:
    // O lookup bidirecional é alcançado com um vetor e um hash map
    std::vector<std::string> strings;
    std::unordered_map<std::string_view, symbol_t> symbols;
};

#endif // RASCUNHO_SYMBOLS_H
