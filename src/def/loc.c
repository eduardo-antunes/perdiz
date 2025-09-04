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

#include "def/loc.h"

Loc loc_init(int line, int col, int visual_length) {
    return (Loc){ .line = line, .col = col, .visual_length = visual_length };
}

int loc_compare(Loc a, Loc b) {
    if(a.line < b.line) return -1;
    if(a.line > b.line) return +1;
    if(a.col < b.col) return -1;
    if(a.col > b.col) return +1;
    if(a.visual_length < b.visual_length) return -1;
    if(a.visual_length > b.visual_length) return +1;
    return 0; // exatamente iguais
}

void loc_extend(Loc *recv, Loc src) {
    if(recv->line != src.line) return;
    if(recv->col > src.col) recv->col = src.col;
    recv->visual_length = (src.col - recv->col) + src.visual_length;
}

#define VEC_impl
#define VEC_name   LocVec
#define VEC_type   Loc
#define VEC_(name) loc_vec_##name
#include "data/vec.h"
