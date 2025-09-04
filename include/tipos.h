/*
Esse arquivo é parte do compilador da linguagem perdiz.
Copyright (C) 2025  Eduardo Antunes S. Vieira <eduardoantunes986@gmail.com>

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#pragma once

#include <stdio.h>
#include <stdbool.h>
#include "string/view.h"

typedef enum {
    CAT_simples, // primitivos
    CAT_vs,      // vetor de tipo simples (otimização)
    CAT_vetor,   // vetor de aninhamento arbitrário
    CAT_estrut,  // estrutura
} Categoria;

typedef enum {
    TIPO_inteiro = 0,
    TIPO_real,
    TIPO_logico,
    TIPO_texto,
    TIPO_carac,
    TIPO_vazio,
    TIPO_qualquer, // usado apenas para funções variádicas
    TIPO_invalido, // sinaliza erros de tipagem
    NUM_TIPOS,
} TipoSimples;

// Representação textual de tipos simples
extern const char *tipo_simples_text [NUM_TIPOS];

typedef struct {
    TipoSimples interno;
    int tam; // negativo -> dinâmico
} VetorSimples;

typedef struct tipo_vetor Vetor;
typedef struct tipo_estrut Estrut;

// -----------------------------------------------------------------------------

// Representação completa de um tipo qualquer
typedef struct {
    Categoria cat;
    union {
        TipoSimples simples;
        VetorSimples vs;
        Vetor *vetor;
        Estrut *estrut;
    } as;
} Tipo;

typedef struct tipo_vetor {
    Tipo interno;
    int tam; // negativo -> dinâmico
} Vetor;

#include "tipos/fields.h"
typedef struct tipo_estrut {
    StringView name;
    Fields fields;
} Estrut;

// -----------------------------------------------------------------------------

#define TIPO_INVAL (Tipo){ .cat = CAT_simples, .as.simples = TIPO_invalido }

// Testam a natureza do tipo dado
bool tipo_num   (Tipo tipo);
bool tipo_inval (Tipo tipo);
bool tipo_vetor (Tipo tipo);
bool tipo_estrut(Tipo tipo);
bool tipo_const (Tipo tipo);

// Checa se um tipo, pensado como um conjunto de valores, contém outro. Outra
// maneira de pensar nessa operação é que ela avalia se existe uma conversão
// implícita que transforme um valor do segundo tipo em um do primeiro
bool tipo_contains(Tipo tipo, Tipo sub);

// Igual à função anterior, mas o primeiro tipo é simples. Conveniência
bool tipo_contains_s(TipoSimples tipo, Tipo sub);

// Caso especial de tipo_contains para expressões inicializadoras. A principal
// diferença em relação à função base é o tratamento de vetores
bool tipo_contains_init(Tipo tipo, Tipo sub);

// Igualdade estrita de tipos
bool tipo_eq(Tipo tipo, Tipo sub);

// Checa se um tipo src pode ser explicitamente convertido em um tipo dst
bool tipo_valid_conv(Tipo dst, Tipo src);

// Obtém o tipo interno de outro, aplicável a vetores e textos
Tipo tipo_interno(Tipo tipo);

// Obtém o tipo interno efetivo de outro, i.e. em vetores de dimensão
// arbitrária, considera o tipo interno do vetor mais interno. Já aproveita e
// calcula o nível de aninhamento
Tipo tipo_interno_efetivo(Tipo tipo, int *depth);

// Verifica se um vetor é dinâmico. É suficiente que apenas um de seus níveis
// seja dinâmico para que ele por inteiro seja considerado como tal
bool tipo_vetor_dinamico(Tipo tipo);

// Verifica se um vetor tem tipo interno efetivo inválido, i.e. é vazio
bool tipo_vetor_vazio(Tipo tipo);

// Fornece o tamanho de um vetor
int tipo_vetor_tam(Tipo tipo);

// Copia um tipo vetor de forma rasa, observando quaisquer conversões
// Note que recv deve conter src (isso deve ser verificado antes)
void tipo_vetor_cpy(Tipo *recv, Tipo src);

// Fornece o nome/os campos de um tipo estrutura
StringView tipo_estrutura_name(Tipo tipo);
Fields *tipo_estrutura_fields(Tipo tipo);

// Imprime um tipo como é escrito pelo usuário
void tipo_print(FILE *out, Tipo tipo);

// -----------------------------------------------------------------------------

#define ARENA_decl
#define ARENA_name EstruturaArena
#define ARENA_type Estrut
#define ARENA_(name) estrut_arena_##name
#include "data/arena.h"

#define ARENA_decl
#define ARENA_name VetorArena
#define ARENA_type Vetor
#define ARENA_(name) vetor_arena_##name
#include "data/arena.h"

typedef struct {
    EstruturaArena estruturas;
    VetorArena vetores;
} TipoArena;

void tipo_arena_init(TipoArena *ar);
void tipo_arena_free(TipoArena *ar);

// Funções/macros para criação de tipos ----------------------------------------

#define tipo_simples_new(t) \
    (Tipo){ .cat = CAT_simples, .as.simples = (t) }

#define tipo_vs_new(intern, n) \
    (Tipo){ .cat = CAT_vs, .as.vs.interno = (intern), .as.vs.tam = (n) }

Tipo tipo_vetor_new(TipoArena *ar, Tipo interno, int tam);
Tipo tipo_estrutura_new(TipoArena *ar, StringView name);
