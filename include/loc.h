#pragma once

// Localização no código
typedef struct {
    int line, col;
    int visual_length; // tamanho em colunas, não em bytes
} Loc;
