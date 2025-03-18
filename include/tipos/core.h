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
    TIPO_carac,
    TIPO_vazio, // função sem retorno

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

// Representação completa de um tipo. Em termos de tamanho, é só um ponteiro
// + uma etiqueta, o que viabiliza passar valores por cópia
typedef struct tipo {
    Categoria cat;
    union {
        TipoSimples simples;
        struct tipo_vetor *vetor;
    } as;
} Tipo;

// Vetores arbitrariamente aninhados
typedef struct tipo_vetor {
    Tipo tipo_interno;
    size_t tamanho;
    bool estatico; // tamanho fixo e determinado
} TipoVetor;

#define mk_tipo(t_simples) (Tipo){.cat = CAT_simples, .as.simples = (t_simples)}
#define TIPO_INVAL mk_tipo(TIPO_invalido)

// -----------------------------------------------------------------------------

// Checa se um tipo é numérico
bool tipo_num(Tipo tipo);

// Checa se um tipo é inválido
bool tipo_inval(Tipo tipo);

// Checa se um tipo, pensado como um conjunto de valores, contém outro. Outra
// maneira de pensar nessa operação é que ela avalia se existe uma conversão
// implícita que transforme um valor do segundo tipo em um do primeiro
bool tipo_contains(Tipo tipo, Tipo contido);

// Igual à função anterior, o primeiro tipo é simples
bool tipo_contains_s(TipoSimples tipo, Tipo contido);

// Copia um tipo vetorial para outro, observando certas ressalvas
void tipo_vetor_copia(Tipo *destino, Tipo src);

// Imprime um tipo como é escrito pelo usuário
void tipo_fprint(FILE *out, Tipo tipo);

// -----------------------------------------------------------------------------

// Checa se um tipo é vetorial
bool tipo_vetor(Tipo tipo);

// Obtém o tipo interno de um tipo vetorial
Tipo tipo_vetor_get_interno(Tipo tipo);
