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

#include <stdbool.h>
#include "string/view.h"

// Iterador de linhas de uma string terminada em 0
typedef struct {
    const char *source;
    int line_num, line_length;
    bool knows_length;
} GetLines;

void getlines_init(GetLines *g, const char *text);

// Avança para uma linha numerada específica
void getlines_goto(GetLines *g, int line_num);

// Fornece a linha atual como um string view
StringView getlines_view(GetLines *g);
