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

#include "def/valor.h"
#include "ast/expr.h"

Valor valor_from_expr(Expr *expr) {
    Valor val;
    switch(expr->tipo) {
    case EXPR_inteiro:
        val.tipo = VALOR_inteiro;
        val.as.inteiro = expr->as.inteiro;
        break;
    case EXPR_real:
        val.tipo = VALOR_real;
        val.as.real = expr->as.real;
        break;
    case EXPR_carac:
        val.tipo = VALOR_carac;
        val.as.carac = expr->as.carac;
        break;
    case EXPR_logico:
        val.tipo = VALOR_logico;
        val.as.logico = expr->as.logico;
        break;
    default:
        val.tipo = VALOR_nulo;
    }
    return val;
}

Expr *valor_to_expr(Ast *ast, Valor val) {
    switch(val.tipo) {
    case VALOR_inteiro : return expr_inteiro_new(ast, val.as.inteiro);
    case VALOR_real    : return expr_real_new(ast, val.as.real);
    case VALOR_carac   : return expr_carac_new(ast, val.as.carac);
    case VALOR_logico  : return expr_logico_new(ast, val.as.logico);
    case VALOR_nulo    : return NULL;
    }
    __builtin_unreachable(); // gcc
}
