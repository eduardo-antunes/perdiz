#ifndef RASCUNHO_COMMON_H
#define RASCUNHO_COMMON_H

// Definições comuns a quase todos os módulos do compilador

// Localização no código-fonte
struct Loc {
    int line;
    int col, end_col;
};

#endif // RASCUNHO_COMMON_H
