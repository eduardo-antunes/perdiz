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

// Define uma estrutura de vetor dinâmico de campos, onde cada um é um par de
// nome e tipo, definido por sua posição ("field ID") - útil na definição dos
// tipos compostos heterogêneos

typedef int Field; // field ID
#define NO_FIELD (Field)(-1) // indicação de erro

#define VEC_decl
#define VEC_name   Fields
#define VEC_type   struct field_bind
#define VEC_(name) fields_vec_##name
#include "data/vec.h"

#include "tipos.h"
#include "string/view.h"

// Adiciona novo campo
void fields_push(Fields *fs, StringView name, Tipo tipo);

// Fornece o id de um campo na lista (busca linear)
Field fields_resolve(const Fields *fs, StringView name);

// Fornece o nome/tipo de um campo dado seu id
StringView fields_get_name(const Fields *fs, Field f);
Tipo fields_get_tipo(const Fields *fs, Field f);

// Imprime os campos de maneira legível
void fields_print(const Fields *fs);
