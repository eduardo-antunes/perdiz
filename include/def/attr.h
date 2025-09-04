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

// Define os atributos sintetizados utilizados na análise semântica do código.
// Tecnicamente, atributos herdados também são utilizados, mas não representados
// de maneira tão explícita

#include "tipos.h"
#include "def/loc.h"
#include <stdbool.h>

// Atributos sintetizados para expressões
typedef struct {
    Loc loc;       // localização (para mensagens de erro)
    Tipo tipo;     // tipo de dados
    bool is_const; // é constante?
} ExprData;

// Atributos sintetizados para instruções
typedef struct {
    // Uma instrução é considerada um retorno lógico se ela poderia ser
    // subtituída por uma instrução retorne sem alterar o fato de a função em
    // que se encontra retornar em todos os caminhos ou não
    bool returns; // é um retorno lógico?
} StmtData;
