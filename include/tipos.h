#pragma once

// Definições relacionadas aos tipos da linguagem. Tipos, como tantas outras
// coisas no compilador, são representados como uniões etiquetadas

#include <stdio.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#include "iter.h"
#include "fields.h"
#include "string/view.h"

// Categorias de tipos na linguagem
typedef enum {
    CAT_simples,
    CAT_vetor,   // vetor de aninhamento arbitrário
    CAT_vs,      // vetor de tipo simples
    CAT_estrut,  // estrutura
} Categoria;

typedef enum {
    TIPO_inteiro,
    TIPO_real,
    TIPO_logico,
    TIPO_texto,
    TIPO_carac,
    TIPO_vazio,    // função sem retorno
    TIPO_invalido, // sinaliza erros de tipagem
} TipoSimples;

typedef struct tipo {
    Categoria cat;
    union {
        TipoSimples simples;
        struct tipo_vetor *vetor;
        struct tipo_estrutura *estrutura;
        struct {
            TipoSimples interno;
            int64_t tam;
        } vs;
    } as;
} Tipo;

typedef struct tipo_vetor {
    Tipo interno;
    int64_t tam; // negativo se for dinâmico
} TipoVetor;

typedef struct tipo_estrutura {
    StringView name;
    Fields fields;
} TipoEstrutura;

// -----------------------------------------------------------------------------

#define TIPO_INVAL (Tipo){.cat = CAT_simples, .as.simples = TIPO_invalido}

bool tipo_num   (Tipo tipo);
bool tipo_inval (Tipo tipo);
bool tipo_vetor (Tipo tipo);
bool tipo_estrutura(Tipo tipo);

// Checa se um tipo, pensado como um conjunto de valores, contém outro. Outra
// maneira de pensar nessa operação é que ela avalia se existe uma conversão
// implícita que transforme um valor do segundo tipo em um do primeiro
bool tipo_contains(Tipo tipo, Tipo sub);

// Igual à função anterior, mas o primeiro tipo é simples. Conveniência
bool tipo_contains_s(TipoSimples tipo, Tipo sub);

// Checa se um tipo b pode ser explicitamente convertido em um tipo a
bool tipo_valid_conv(Tipo dst, Tipo src);

// Diz se um tipo pode ser constante
bool tipo_const(Tipo tipo);

// Copia um tipo vetor de forma rasa, observando quaisquer conversões
// Note que recv deve conter src (isso deve ser verificado antes)
void tipo_vetor_cpy(Tipo *recv, Tipo src);

// Fornece o tamanho de um vetor
int64_t tipo_vetor_tam(Tipo tipo);

// Obtém o tipo interno de outro, aplicável a vetores e textos
Tipo tipo_interno(Tipo tipo);

// Obtém uma referência aos campos de uma estrutura
Fields *tipo_estrutura_fields(Tipo tipo);

// Fornece o nome de um tipo estrutura
StringView tipo_estrutura_name(Tipo tipo);

// Imprime um tipo como é escrito pelo usuário
void tipo_print(FILE *out, Tipo tipo);

// -----------------------------------------------------------------------------

#define tipo_simples_new(t) (Tipo){.cat = CAT_simples, .as.simples = (t)}
#define tipo_vs_new(intern, n) \
    (Tipo){ .cat = CAT_vs, .as.vs.interno = (intern), .as.vs.tam = (n)}

typedef struct {
    struct t_est *first, *last;
    size_t total_capacity;
} EstruturaArena;

typedef struct {
    struct tvr *first, *last;
    size_t total_capacity;
} VetorArena;

typedef struct {
    EstruturaArena estruturas;
    VetorArena vetores;
} TipoArena;

void tipo_arena_init(TipoArena *a);
void tipo_arena_free(TipoArena *a);

// Aloca tipo vetor. O tamanho é negativo se ele for dinâmico
Tipo tipo_vetor_new(TipoArena *a, Tipo interno, int64_t tam);

// Aloca tipo estrutura com campos vazios
Tipo tipo_estrutura_new(TipoArena *a, StringView name);

// Avança para o próximo tipo vetorial
const TipoVetor *tipo_vetor_next(const TipoArena *a, Iter *iter);

// Avança para o próximo tipo estrutura
const TipoEstrutura *tipo_estrutura_next(const TipoArena *a, Iter *iter);
