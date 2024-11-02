#include "str.h"
#include <cassert>

#include <memory>
#include <string>
#include <string_view>
using std::string;
using std::string_view;
using std::make_unique;

// Obtém um índice que representa a string dada unicamente,internalizando-a
// no repositório caso isso já não tenha ocorrido
Str String_repo::get(std::string_view str) {
    // Checa se a string dada já foi internalizada previamente
    auto entry = ids_.find(str);
    if(entry != ids_.end())
        return entry->second;

    // Realiza a internalização em si. É feita uma cópia da string dada,
    // armazenada no heap; essa cópia é então referenciada pelas chaves do
    // hash map. Isso garante que elas permancerão válidas durante toda a
    // vida do repositório de strings
    int n = strings_.size();
    std::unique_ptr<string> str_copy = make_unique<string>(str);
    ids_[string_view(*str_copy)] = n;
    strings_.push_back(std::move(str_copy));
    return n;
}

// Fornece uma string dado seu ID
std::string_view String_repo::show(Str id) const {
    assert(id >= 0 && "[?] Nada de índices negativos!");
    return string_view(*strings_[id]);
}
