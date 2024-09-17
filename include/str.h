#ifndef RASCUNHO_STR_H
#define RASCUNHO_STR_H

// Internalização de strings é uma técnica utilizada para acelerar comparações.
// A ideia é guardar uma única cópia de cada string, associando um ID a cada
// uma. A igualdade de duas strings pode então ser testada internalizando-as e
// comparando seus IDs. O compilador utilize essa estratégia para
// identificadores.

#include <vector>
#include <cstdint>
#include <string_view>
#include <unordered_map>

// Identificador numérico de cada string
using StringId = uint32_t;

// Repositório de strings internalizadas
class StringRepo {
public:
    StringId get(std::string_view str);       // fornece um ID para a string dada
    std::string_view show(StringId id) const; // fornece uma string dado seu ID

private:
    std::unordered_map<std::string_view, StringId> ids_;
    std::vector<std::string> strings_;
};

#endif // RASCUNHO_STR_H
