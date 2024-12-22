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

#define NO_TIPO (Tipo) { .cat = CAT_simples, .as.simples = TIPO_invalido }

// Checa se dois tipos são iguais
bool tipo_eq(Tipo t0, Tipo t1);

// Checa se um tipo é igual a um tipo simples específico
bool tipo_simples_eq(Tipo tipo, TipoSimples t);

// Checa se um tipo é simples e numérico (real ou inteiro)
bool tipo_simples_num(Tipo tipo);
