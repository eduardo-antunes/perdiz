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

// Define uma representação para valores que podem ser computados em tempo de
// compilação. Tal representação é essencial para a implementação da otimização
// de propagação de constantes, que, por sua vez, tem grande contribuição
// também para a usabilidade da linguage, substituindo o #define de C

#include <stdint.h>
#include <stdbool.h>
#include "utils/unicode.h"

typedef struct expr Expr;
typedef struct ast Ast;

typedef enum {
    VALOR_inteiro,
    VALOR_real,
    VALOR_carac,
    VALOR_logico,
    VALOR_nulo,
} TipoValor;

typedef struct {
    union {
        int32_t inteiro;
        double real;
        bool logico;
        ch32 carac;
    } as;
    TipoValor tipo;
} Valor;

#define VALOR_NULO (Valor){.tipo=VALOR_nulo}

Valor valor_from_expr(Expr *expr);
Expr *valor_to_expr(Ast *ast, Valor val);
