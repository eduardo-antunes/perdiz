#pragma once

// Definições relacionadas aos tipos da linguagem. Tipos, como tantas outras
// coisas no compilador, são representados como uniões etiquetadas.

#include <stdio.h>
#include <stddef.h>
#include <stdbool.h>

typedef enum {
    TIPO_inteiro = 0,
    TIPO_real,
    TIPO_logico,
    TIPO_texto,

    TIPO_invalido,
    NUM_TIPOS,
} TipoSimples;

// Representações textuais dos tipos simples
extern const char *tipo_simples_text [NUM_TIPOS];

// Categorias de tipos na linguagem
typedef enum {
    CAT_simples = 0,
    CAT_vetor,
} Categoria;

typedef struct tipo_vetor TipoVetor; // pré-declaração

// Representação completa de um tipo. Em termos de tamanho, é só um ponteiro
// + uma etiqueta, o que viabiliza passar valores por cópia
typedef struct tipo {
    Categoria cat;
    union {
        TipoSimples simples;
        TipoVetor *vetor;
    } as;
} Tipo;

// Vetores arbitrariamente aninhados
typedef struct tipo_vetor {
    Tipo tipo_interno;
    size_t tamanho;
} TipoVetor;

#define TIPO_NULO (Tipo){ .cat = CAT_simples, .as.simples = TIPO_invalido }

// Os tipos dados são iguais?
bool tipo_eq(Tipo t0, Tipo t1);

// Os tipos dados são compatíveis? Isto é, quando sujeitos a coersão, eles vem
// a tornar-se iguais. Também leva em consideração a propriedade do tipo
// inválido de "desligar" a verificação de tipos. NOTA: considera-se que a
// coersão seria aplicada a t1, então essa operação não é comutativa
bool tipo_compat(Tipo t0, Tipo t1);

// O tipo dado é um tipo simples específico?
bool tipo_simples_eq(Tipo tipo, TipoSimples t);

// O tipo dado é compatível com um tipo simples específico?
bool tipo_simples_compat(Tipo tipo, TipoSimples t);

// O tipo dado é numérico (i.e. inteiro ou real)?
bool tipo_num(Tipo tipo);

// O tipo dado é inválido?
bool tipo_invalido(Tipo tipo);

// Imprime um tipo de forma legível e compacta
void tipo_print(FILE *f, Tipo tipo);
