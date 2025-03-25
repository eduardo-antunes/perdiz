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

#define tipo_from_simples(t) (Tipo){.cat = CAT_simples, .as.simples = (t)}
#define TIPO_INVAL tipo_from_simples(TIPO_invalido)

// -----------------------------------------------------------------------------

bool tipo_is_num   (Tipo tipo);
bool tipo_is_vetor (Tipo tipo);
bool tipo_is_inval (Tipo tipo);

// Checa se um tipo, pensado como um conjunto de valores, contém outro. Outra
// maneira de pensar nessa operação é que ela avalia se existe uma conversão
// implícita que transforme um valor do segundo tipo em um do primeiro
bool tipo_contains(Tipo tipo, Tipo contido);

// Igual à função anterior, mas o primeiro tipo é simples. Conveniência
bool tipo_contains_s(TipoSimples tipo, Tipo contido);

// -----------------------------------------------------------------------------

// Copia um tipo vetorial para outro de forma rasa
void tipo_vetor_copia(Tipo *destino, Tipo src);

// Imprime um tipo como é escrito pelo usuário
void tipo_print(FILE *out, Tipo tipo);

// Obtém o tipo interno de um tipo vetorial
Tipo tipo_vetor_get_interno(Tipo tipo);

// -----------------------------------------------------------------------------

typedef struct {
    struct tipo_vetor_region *first, *last;
    size_t total_capacity;
} TipoArena;

void tipo_arena_init(TipoArena *a);

void tipo_arena_free(TipoArena *a);

// Aloca um novo tipo vetorial, inicializa-o e retorna-o como parte de uma
// representação completa de um tipo. O tamanho está estaticamente determinado
Tipo tipo_vetor_estatico_new(TipoArena *a, Tipo tipo_interno, size_t tamanho);

// Aloca um novo tipo vetorial, dinâmico (incompleto)
Tipo tipo_vetor_dinamico_new(TipoArena *a, Tipo tipo_interno);
