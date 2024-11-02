#ifndef RASCUNHO_STR_H
#define RASCUNHO_STR_H

// Internalização de strings é uma técnica utilizada para acelerar comparações.
// A ideia é guardar uma única cópia de cada string, associando um ID a cada
// uma. A igualdade de duas strings pode então ser testada internalizando-as e
// comparando seus IDs. O compilador utilize essa estratégia para
// identificadores.

#include <vector>
#include <string_view>
#include <unordered_map>
#include <memory>

// Identificador numérico de cada string. Um identificador negativo significa
// indica uma string inválida, que não pode ser exibida
using Str = int;
constexpr Str NO_STR = static_cast<Str>(-1); // string inválida

// Repositório de strings internalizadas
class String_repo {
public:
    Str get(std::string_view str); // fornece um ID para a string dada
    std::string_view show(Str id) const; // fornece uma string dado seu ID

private:
    std::unordered_map<std::string_view, Str> ids_;
    std::vector<std::unique_ptr<std::string>> strings_;
};

#endif // RASCUNHO_STR_H
