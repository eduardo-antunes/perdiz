#include <stdio.h>
#include <stdbool.h>
#include "tipos/core.h"

// Representações textuais dos tipos simples
const char *tipo_simples_text [NUM_TIPOS] = {
    [ TIPO_inteiro  ] = "inteiro"     ,
    [ TIPO_real     ] = "real"        ,
    [ TIPO_logico   ] = "lógico"      ,
    [ TIPO_texto    ] = "texto"       ,
    [ TIPO_carac    ] = "caractere"   ,
    [ TIPO_vazio    ] = "vazio"       ,
    [ TIPO_invalido ] = "<inválido>"  ,
};

bool tipo_num(Tipo tipo) {
    if(tipo.cat != CAT_simples) return false;
    return tipo.as.simples == TIPO_inteiro
        || tipo.as.simples == TIPO_real
        || tipo.as.simples == TIPO_invalido;
}

bool tipo_inval(Tipo tipo) {
    if(tipo.cat != CAT_simples) return false;
    return tipo.as.simples == TIPO_invalido;
}

// Checa se um tipo é igual a TIPO_INVAL
static bool invalido(Tipo tipo) {
    return tipo.cat == CAT_simples && tipo.as.simples == TIPO_invalido;
}

bool tipo_contains(Tipo tipo, Tipo contido) {
    if(invalido(tipo) || invalido(contido)) return true;
    if(tipo.cat != contido.cat) return false;
    switch(tipo.cat) {
        case CAT_simples:
            if(tipo.as.simples == TIPO_real
                    && contido.as.simples == TIPO_inteiro) return true;
            return tipo.as.simples == contido.as.simples;
        case CAT_vetor:
            if(!tipo_contains(tipo.as.vetor->tipo_interno,
                        contido.as.vetor->tipo_interno)) return false;
            if(!tipo.as.vetor->estatico || !contido.as.vetor->estatico)
                return true;
            // Um vetor de tamanho menor pode ser "esticado" para um de tamanho
            // maior. Portanto, nesse caso, há compatibilidade
            return tipo.as.vetor->tamanho >= contido.as.vetor->tamanho;
    }
    __builtin_unreachable(); // gcc
}

bool tipo_contains_s(TipoSimples tipo, Tipo contido) {
    if(tipo == TIPO_invalido) return true;
    if(contido.cat != CAT_simples) return false;
    if(contido.as.simples == TIPO_invalido) return true;
    if(tipo == TIPO_real && contido.as.simples == TIPO_inteiro) return true;
    return tipo == contido.as.simples;
}

void tipo_vetor_copia(Tipo *destino, Tipo src) {
    destino->as.vetor->estatico = src.as.vetor->estatico;
    destino->as.vetor->tamanho = src.as.vetor->tamanho;
    if(!tipo_inval(src.as.vetor->tipo_interno))
        destino->as.vetor->tipo_interno = src.as.vetor->tipo_interno;
}

void tipo_fprint(FILE *f, Tipo tipo) {
    switch(tipo.cat) {
        case CAT_simples:
            fprintf(f, "%s", tipo_simples_text[tipo.as.simples]);
            break;
        case CAT_vetor:
            if(tipo.as.vetor->estatico)
                fprintf(f, "[%zu]", tipo.as.vetor->tamanho);
            else fprintf(f, "[]"); // tamanho não especificado
            tipo_fprint(f, tipo.as.vetor->tipo_interno);
            break;
    }
}

// -----------------------------------------------------------------------------

bool tipo_vetor(Tipo tipo) {
    if(tipo_inval(tipo)) return true;
    return tipo.cat == CAT_vetor;
}

Tipo tipo_vetor_get_interno(Tipo tipo) {
    if(tipo.cat != CAT_vetor) {
        if(tipo.cat == CAT_simples
                && tipo.as.simples == TIPO_texto)
            // Um texto pode ser tratado como um vetor de caracteres dentro de
            // certos contextos específicos
            return mk_tipo(TIPO_carac);
        return TIPO_INVAL;
    }
    return tipo.as.vetor->tipo_interno;
}
