#include "loc.h"

int loc_compare(Loc a, Loc b) {
    // A localização com o menor número de linha é a menor
    if(a.line < b.line) return -1;
    if(a.line > b.line) return 1;

    // Se os números de linha são iguais, vale o número de coluna
    if(a.col < b.col) return -1;
    if(a.col > b.col) return 1;

    // Se as localizações começam exatamente no mesmo ponto, a que tem um menor
    // tamanho visual recebe prioridade. Essa parte é a mais arbitrária
    if(a.visual_length < b.visual_length) return -1;
    if(a.visual_length > b.visual_length) return 1;

    return 0; // exatamente iguais
}
