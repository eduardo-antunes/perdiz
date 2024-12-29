#include <stdio.h>
#include <assert.h>
#include "tipos/core.h"

const char *tipo_simples_text [NUM_TIPOS] = {
    [ TIPO_inteiro  ] = "inteiro" ,
    [ TIPO_real     ] = "real"    ,
    [ TIPO_logico   ] = "lógico"  ,
    [ TIPO_texto    ] = "texto"   ,
    [ TIPO_invalido ] = "<inválido>" ,
};

bool tipo_eq(Tipo t0, Tipo t1) {
    if(t0.cat != t1.cat) return false;
    switch(t0.cat) {
        case CAT_simples:
            return t0.as.simples == t1.as.simples;
        case CAT_vetor:
            if(!tipo_eq(t0.as.vetor->tipo_interno, t1.as.vetor->tipo_interno))
                return false;
            return t0.as.vetor->tamanho == t1.as.vetor->tamanho;
    }
    assert(0);
}

bool tipo_compat(Tipo t0, Tipo t1) {
    if(tipo_invalido(t0) || tipo_invalido(t1)) return true;
    if(tipo_simples_eq(t0, TIPO_real) && tipo_num(t1)) return true;
    // Outro caso de compatibilidade: se t0 for um tipo vetorial com dimensão
    // maior que t1. Os valores "faltantes" seriam preenchidos com 0s
    if(t0.cat == CAT_vetor && t1.cat == CAT_vetor
            && t0.as.vetor->tamanho >= t1.as.vetor->tamanho) return true;

    return tipo_eq(t0, t1);
}

bool tipo_simples_eq(Tipo tipo, TipoSimples t) {
    if(tipo.cat != CAT_simples) return false;
    return tipo.as.simples == t;
}

bool tipo_simples_compat(Tipo tipo, TipoSimples t) {
    if(tipo.cat != CAT_simples) return false;
    if(tipo.as.simples == TIPO_invalido
            || t == TIPO_invalido) return true;
    if(tipo.as.simples == TIPO_inteiro
            && t == TIPO_real) return true;
    return tipo.as.simples == t;
}

bool tipo_num(Tipo tipo) {
    if(tipo.cat != CAT_simples) return false;
    return tipo.as.simples == TIPO_inteiro
        || tipo.as.simples == TIPO_real;
}

bool tipo_invalido(Tipo tipo) {
    return tipo_simples_eq(tipo, TIPO_invalido);
}

void tipo_print(FILE *f, Tipo tipo) {
    switch(tipo.cat) {
        case CAT_simples:
            fprintf(f, "%s", tipo_simples_text[tipo.as.simples]);
            break;
        case CAT_vetor:
            fprintf(f, "[%zu]", tipo.as.vetor->tamanho);
            tipo_print(f, tipo.as.vetor->tipo_interno);
            break;
    }
}
