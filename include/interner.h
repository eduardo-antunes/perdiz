#ifndef RASCUNHO_INTERNER_H
#define RASCUNHO_INTERNER_H

// Internalização de strings é uma técnica utilizada para acelerar comparações.
// A ideia é guardar uma única cópia de cada string. O endereço dessa cópia
// única (ou algum índice que a ele se refira) passa a representar aquele
// objeto, e pode ser usado em comparações em vez do texto em si. No compilador,
// utiliza-se essa técnica para identificadores, por exemplo.

#include <cstdint>
#include <unordered_map>
#include <string_view>
#include <vector>

using StrRef = uint32_t;

class StrInterner {
public:
    // Obtém um índice que representa a string dada unicamente,internalizando-a
    // caso isso já não tenha ocorrido
    StrRef get(std::string_view str);

private:
    std::unordered_map<std::string_view, StrRef> ref_;
    std::vector<std::string> strings_;
};

#endif // RASCUNHO_INTERNER_H
