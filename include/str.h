#ifndef RASCUNHO_STR_H
#define RASCUNHO_STR_H

// Internalização de strings é uma técnica utilizada para acelerar comparações.
// A ideia é guardar uma única cópia de cada string, associando um ID a cada
// uma. A igualdade de duas strings pode então ser testada internalizando-as e
// comparando seus IDs. O compilador utilize essa estratégia para
// identificadores.

#include <cstdint>
#include <unordered_map>
#include <string_view>
#include <vector>

// Identificador numérico de cada string
using StringId = uint32_t;

// Repositório de strings internalizadas
class StringRepo {
public:
    // Obtém um índice que representa a string dada unicamente,internalizando-a
    // no repositório caso isso já não tenha ocorrido
    StringId get(std::string_view str);

private:
    std::unordered_map<std::string_view, StringId> ids_;
    std::vector<std::string> strings_;
};

#endif // RASCUNHO_STR_H
