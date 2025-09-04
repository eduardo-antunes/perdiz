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

#include <stddef.h>
#include <stdint.h>

#include "string/hash.h"

// O algoritmo implementado aqui é o clássico FNV-1a de 64 bits. É um algoritmo
// razoavelmente decente, bastante conciso e direto ao ponto

#define FNV_OFFSET 14695981039346656037UL
#define FNV_PRIME  1099511628211UL

uint64_t hash_sv(StringView sv) {
    uint64_t hash = FNV_OFFSET;
    for (int i = 0; i < sv.len && sv.text[i] != '\0'; ++i) {
        hash ^= (uint64_t)(unsigned char)(sv.text[i]);
        hash *= FNV_PRIME;
    }
    return hash;
}

#undef FNV_PRIME
#undef FNV_OFFSET
