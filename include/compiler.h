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

#include "config.h"
#include "string/repo.h"
#include "def/prog_desc.h"

// Representação de uma instância do compilador
typedef struct {
    const Config *config;
    StringRepo strings;

    bool prelude_loaded;
    ProgramDesc prelude;
} Compiler;

void compiler_init(Compiler *c, const Config *cfg);
void compiler_free(Compiler *c);

// Executa o compilador, retornando um código de saída
int compiler_exec(Compiler *c);
