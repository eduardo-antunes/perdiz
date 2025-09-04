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

// Localização no código-fonte
typedef struct {
    int line, col;
    int visual_length; // tamanho da localização em colunas e não bytes
} Loc;

#define NO_LOC (Loc){ -1, -1, -1 }

Loc loc_init(int line, int col, int visual_length);

// Compara localizações. Usado, por exemplo, para ordenar diagnósticos na ordem
// em que eles aparecem no código. É uma comparação estilo <=>
int loc_compare(Loc a, Loc b);

// "Estende" uma localização para que inclua outra. Usado, por exemplo, para
// computar a localização de uma expressão a partir das localizações de suas
// partes integrantes
void loc_extend(Loc *recv, Loc src);

#define VEC_decl
#define VEC_name   LocVec
#define VEC_type   Loc
#define VEC_(name) loc_vec_##name
#include "data/vec.h"
