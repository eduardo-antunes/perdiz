#ifndef RASCUNHO_DIAG_LOC_H
#define RASCUNHO_DIAG_LOC_H

#include <cassert>

// Localização no código-fonte
struct Loc {
    int line, col; // linha e coluna
    int length;    // tamanho em colunas (codepoints)

    // Estende a localização atual para que inclua a localização dada. Só
    // deveria ser usado quando a localização dada está à frente
    void extend_to(const Loc &other) {
        // A outra localização deve estar à frente da atual e na mesma linha
        if(this->line != other.line) return;
        this->length = other.col - col;
        assert(this->length >= 0 && "[?] Problemas com localização");
    }
};

// Essa definição é necessária para permitir ordenação de localizações
inline bool operator<(const Loc &a, const Loc &b) {
    if(a.line < b.line) return true;
    if(a.line > b.line) return false;
    // Se as duas localizações estiverem na mesma linha, a coluna de início é
    // o fator determinante. O tamanho não é considerado
    return a.col < b.col;
}

#endif // RASCUNHO_DIAG_LOC_H
