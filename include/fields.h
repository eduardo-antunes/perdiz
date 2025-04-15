#pragma once

// Define uma estrutura de vetor dinâmico de campos, onde cada um é um par
// nome + tipo. Usado para a definição de tipos compostos heterogêneos

#include <stddef.h>

#include "string/view.h"
typedef struct tipo Tipo;

typedef struct {
    struct field_bind *contents;
    size_t count, capacity;
} Fields;

void fields_init(Fields *fs);
void fields_free(Fields *fs);

// Adiciona novo campo com nome e tipo
void fields_push(Fields *fs, StringView name, Tipo tipo);

// Imprime os campos
void fields_print(const Fields *fs);
