#pragma once

// Define uma estrutura de vetor dinâmico de campos, onde cada um é um par
// nome + tipo. Usado para a definição de tipos compostos heterogêneos

#include <stddef.h>
#include <stdint.h>

#include "string/view.h"
typedef struct tipo Tipo;

typedef int64_t FieldId;
#define NO_FIELD (FieldId)(-1)

typedef struct {
    struct field_bind *contents;
    size_t count, capacity;
} Fields;

void fields_init(Fields *fs);
void fields_free(Fields *fs);

// Adiciona novo campo com nome e tipo
void fields_push(Fields *fs, StringView name, Tipo tipo);

// Fornece o id de um campo na estrutura
FieldId fields_resolve(const Fields *fs, StringView name);

// Fornece o nome de um campo pelo seu id
StringView fields_get_name(const Fields *fs, FieldId id);

// Fornece o tipo de um campo pelo seu id
Tipo fields_get_tipo(const Fields *fs, FieldId id);

// Imprime os campos
void fields_print(const Fields *fs);
