#ifndef RASCUNHO_DIAG_LOC_H
#define RASCUNHO_DIAG_LOC_H

#include <cassert>

// Localização no código-fonte
struct Loc {
    int line, col; // linha e coluna
    int length;    // tamanho em colunas (codepoints)

    // Estende a localização atual para que inclua a localização dada. Só
    // deveria ser usado quando a localização dada está à frente
    // TODO revisar esse método
    void extend_to(const Loc &other) {
        if(this->line != other.line) {
            // Caso as localizações não estejam na mesma linha, o tamanho é
            // fixado em um valor negativo para indicar que a localização se
            // estende pelo restante da linha. Essa é a única situação onde esse
            // campo pode ser negativo!
            this->length = -1;
            return;
        }
        this->length = other.col - col + other.length;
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
