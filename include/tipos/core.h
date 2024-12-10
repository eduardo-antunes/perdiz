#pragma once

// Definições relacionadas aos tipos da linguagem. Tipos, como tantas outras
// coisas no compilador, são representados como uniões etiquetadas.

#include <stddef.h>
#include <stdbool.h>

// Tipos básicos (primitivos) da linguagem
typedef enum {
    TB_invalido = -1,
    TB_inteiro = 0,
    TB_real,
    TB_logico,
    TB_texto,
} TipoBasico;

// Classes de tipos na linguagem
typedef enum {
    TIPO_basico = 0,
    TIPO_vetor,
} Tipo_t;

typedef struct tipo_vetor TipoVetor; // pré-declaração

// Representação completa de um tipo
typedef struct tipo {
    Tipo_t tag;
    union {
        TipoBasico basico;
        TipoVetor *vetor; // alocado dinamicamente
    } as;
} Tipo;

// Tipos vetoriais são definidos por seu tamanho e pelo tipo de seus elementos
typedef struct tipo_vetor {
    Tipo tipo_interno;
    size_t tamanho;
} TipoVetor;

#define TIPO_INVALIDO (Tipo){.tag=TIPO_basico, .as.basico=TB_invalido}

// Inicializa um tipo vetorial
void tipo_vetor_init(TipoVetor *t, Tipo tipo_interno, size_t tamanho);
