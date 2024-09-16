#include <string>
#include <string_view>

#include "interner.h"

using std::string;
using std::string_view;

// Obtém um índice que representa a string dada unicamente,internalizando-a
// caso isso já não tenha ocorrido
StrRef StrInterner::get(std::string_view str) {
    auto entry = ref_.find(str);
    if(entry != ref_.end())
        // Internalização já foi feita antes
        return entry->second;
    // Internalização é necessária
    int n = strings_.size();
    strings_.push_back(string(str));
    ref_[str] = n;
    return n;
}
