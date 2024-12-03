#include "tipos/core.h"

void tipo_vetor_init(TipoVetor *t, Tipo tipo_interno, size_t tamanho) {
    t->tipo_interno = tipo_interno;
    t->tamanho = tamanho;
}
