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

// sem guardas de inclusão
// vec.h: vetor dinâmico genérico

// Constantes obrigatórias:
// * VEC_name -> nome do tipo vetor
// * VEC_type -> tipo dos itens no vetor
// * VEC_(name) -> usada para prefixar nomes

// Constantes opcionais:
// * VEC_decl -> inclui a declaração
// * VEC_impl -> inclui a implementação
// * VEC_initial_cap -> capacidade inicial (16)
// * VEC_elem_init(e) -> usada para inicializar elementos
// * VEC_elem_free(e) -> usada para desalocar elementos

#if defined(VEC_name) && defined(VEC_type) && defined(VEC_)
#if defined(VEC_decl) || defined(VEC_impl)

#include <stdbool.h>

#ifdef VEC_decl
typedef struct {
    VEC_type *contents;
    int count, capacity;
} VEC_name;
#endif

void VEC_(init)(VEC_name *vec);
void VEC_(free)(VEC_name *vec);

// Adiciona um novo elemento ao final do vetor. Se VEC_elem_init estiver
// definido, o novo elemento será simplesmente inicializado em vez de recebido
#ifdef VEC_elem_init
int VEC_(push)(VEC_name *vec);
#else
int VEC_(push)(VEC_name *vec, VEC_type value);
#endif

// Remove o último elemento do vetor
void VEC_(pop)(VEC_name *vec);

// Retorna o último elemento
VEC_type *VEC_(top)(const VEC_name *vec);

// Checa se um índice é válido
bool VEC_(exists)(const VEC_name *vec, int i);

// Fornece o elemento no índice fornecido (não checa sua validade)
VEC_type *VEC_(get)(const VEC_name *vec, int i);

// Atribui um elemento a uma posição
void VEC_(set)(VEC_name *vec, int i, VEC_type value);

// Ajusta a capacidade de memória do vetor para um tamanho especificado
void VEC_(resize)(VEC_name *vec, int capacity);

// Apaga os conteúdos de um vetor mantendo sua alocação
void VEC_(clear)(VEC_name *vec);

#endif // declaração

// Implementação ---------------------------------------------------------------

#ifdef VEC_impl

#ifndef VEC_initial_cap
# define VEC_initial_cap 16
#endif

#include <assert.h>
#include <string.h>
#include "utils/memory.h"

void VEC_(init)(VEC_name *vec) {
    vec->contents = NULL;
    vec->count = vec->capacity = 0;
}

void VEC_(free)(VEC_name *vec) {
# ifdef VEC_elem_free
    for(int i = 0; i < vec->count; ++i)
        VEC_elem_free(&vec->contents[i]);
# endif
    free_mem(vec->contents);
    VEC_(init)(vec);
}

#ifdef VEC_elem_init
int VEC_(push)(VEC_name *vec) {
#else
int VEC_(push)(VEC_name *vec, VEC_type value) {
#endif
    if(vec->count + 1 > vec->capacity) {
        vec->capacity = (vec->capacity == 0) ? VEC_initial_cap
            : vec->capacity * 2;
        vec->contents = realloc_mem(vec->contents,
                vec->capacity, sizeof(VEC_type));
    }
# ifdef VEC_elem_init
    VEC_elem_init(&vec->contents[vec->count]);
# else
    vec->contents[vec->count] = value;
# endif
    return vec->count++;
}

void VEC_(pop)(VEC_name *vec) {
    if(vec->count == 0) return;
    vec->count -= 1;
# ifdef VEC_elem_free
    VEC_elem_free(&vec->contents[vec->count]);
# endif
}

VEC_type *VEC_(top)(const VEC_name *vec) {
    if(vec->count == 0) return NULL;
    return &vec->contents[vec->count - 1];
}

bool VEC_(exists)(const VEC_name *vec, int i) {
    return i >= 0 && i < vec->count;
}

VEC_type *VEC_(get)(const VEC_name *vec, int i) {
    assert(VEC_(exists)(vec, i)); // apenas em debug
    return &vec->contents[i];
}

void VEC_(set)(VEC_name *vec, int i, VEC_type value) {
    assert(i >= 0 && i < vec->capacity); // apenas em debug
    if(i + 1 > vec->count) vec->count = i + 1;
    vec->contents[i] = value;
}

void VEC_(resize)(VEC_name *vec, int capacity) {
    vec->contents = realloc_mem(vec->contents, capacity, sizeof(VEC_type));
    vec->capacity = capacity;
    if(vec->count > vec->capacity)
        vec->count = vec->capacity;
    for(int i = vec->count; i < vec->capacity; ++i) {
# ifdef VEC_elem_init
        VEC_elem_init(&vec->contents[i]);
# else
        // Isso é necessário para garantir que não haja lixo de memória
        // em nenhuma parte do vetor dinamicamente aumentado
        memset(&vec->contents[i], 0, sizeof(VEC_type));
# endif
    }
}

void VEC_(clear)(VEC_name *vec) {
    vec->count = 0;
}

#endif // implementação

// -----------------------------------------------------------------------------

#endif // constantes obrigatórias
#undef VEC_decl
#undef VEC_impl
#undef VEC_name
#undef VEC_type
#undef VEC_
#undef VEC_initial_cap
#undef VEC_elem_init
#undef VEC_elem_free
