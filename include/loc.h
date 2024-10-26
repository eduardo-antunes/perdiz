#ifndef RASCUNHO_LOC_H
#define RASCUNHO_LOC_H

#include <cassert>

// Localização no código-fonte
struct Loc {
    int line, col;
    int length;

    void extend_to(Loc other) {
        // A outra localização deve estar à frente da atual e na mesma linha
        if(line != other.line) return;
        length = other.col - col;
        assert(length >= 0 && "[?] Problemas com localização");
    }
};

#endif // RASCUNHO_LOC_H
