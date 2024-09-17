#include <string>
#include <string_view>
#include "str.h"

using std::string;
using std::string_view;

// Obtém um índice que representa a string dada unicamente,internalizando-a
// no repositório caso isso já não tenha ocorrido
StringId StringRepo::get(std::string_view str) {
    auto entry = ids_.find(str);
    // Se a internalização já foi feita, basta retornar o ID
    if(entry != ids_.end()) return entry->second;

    int n = strings_.size();
    strings_.push_back(string(str));
    ids_[str] = n;
    return n;
}

// Fornece uma string dado seu ID
std::string_view StringRepo::show(StringId id) const {
    return string_view(strings_[id]);
}
