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

#include "def/operators.h"

const char *unop_text[NUM_UNOP] = {
    [ UNOP_mais    ] = "mais"    ,
    [ UNOP_menos   ] = "menos"   ,
    [ UNOP_negacao ] = "negação" ,
};

const char *binop_text[NUM_BINOP] = {
    [ BINOP_sum        ] = "soma"            ,
    [ BINOP_sub        ] = "subtração"       ,
    [ BINOP_mul        ] = "produto"         ,
    [ BINOP_div        ] = "divisão"         ,
    [ BINOP_idiv       ] = "divisão-inteira" ,
    [ BINOP_mod        ] = "módulo"          ,
    [ BINOP_less       ] = "menor-que"       ,
    [ BINOP_less_eq    ] = "menor-igual"     ,
    [ BINOP_greater    ] = "maior-que"       ,
    [ BINOP_greater_eq ] = "maior-igual"     ,
    [ BINOP_eq         ] = "igual"           ,
    [ BINOP_ne         ] = "diferente"       ,
    [ BINOP_disj       ] = "disjunção"       ,
    [ BINOP_conj       ] = "conjunção"       ,
};

OperatorClass binop_class [NUM_BINOP] = {
    [ BINOP_sum        ] = OP_num,
    [ BINOP_sub        ] = OP_num,
    [ BINOP_mul        ] = OP_num,
    [ BINOP_div        ] = OP_num_real,
    [ BINOP_idiv       ] = OP_num_inteiro,
    [ BINOP_mod        ] = OP_inteiro,
    [ BINOP_less       ] = OP_relacional,
    [ BINOP_less_eq    ] = OP_relacional,
    [ BINOP_greater    ] = OP_relacional,
    [ BINOP_greater_eq ] = OP_relacional,
    [ BINOP_eq         ] = OP_eq,
    [ BINOP_ne         ] = OP_eq,
    [ BINOP_disj       ] = OP_logico,
    [ BINOP_conj       ] = OP_logico,
};

OperatorClass unop_class [NUM_BINOP] = {
    [ UNOP_mais  ] = OP_num,
    [ UNOP_menos ] = OP_num,
    [ UNOP_negacao ] = OP_logico,
};
