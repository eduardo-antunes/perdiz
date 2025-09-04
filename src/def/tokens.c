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

#include "def/tokens.h"

// Representações textuais dos tipos de tokens, para fins de mensagens de erro
const char *token_text [ NUM_TOKENS ] = {
    [ TOK_end     ] = "fim do código" ,
    [ TOK_inteiro ] = "inteiro"       ,
    [ TOK_real    ] = "número real"   ,
    [ TOK_logico  ] = "valor lógico"  ,
    [ TOK_texto   ] = "texto"         ,
    [ TOK_carac   ] = "caractere"     ,
    [ TOK_ident   ] = "identificador" ,
    [ TOK_const   ] = "constante"     ,

    [ TOK_open_paren   ] = "("  ,
    [ TOK_close_paren  ] = ")"  ,
    [ TOK_open_square  ] = "["  ,
    [ TOK_close_square ] = "]"  ,
    [ TOK_open_curly   ] = "{"  ,
    [ TOK_close_curly  ] = "}"  ,
    [ TOK_ampersand    ] = "&"  ,
    [ TOK_semi         ] = ";"  ,
    [ TOK_left_arrow   ] = "<-" ,
    [ TOK_right_arrow  ] = "->" ,
    [ TOK_comma        ] = ","  ,
    [ TOK_dot          ] = "."  ,
    [ TOK_colon        ] = ":"  ,

    [ TOK_plus       ] = "+"   ,
    [ TOK_minus      ] = "-"   ,
    [ TOK_star       ] = "*"   ,
    [ TOK_slash      ] = "/"   ,
    [ TOK_dslash     ] = "//"  ,
    [ TOK_percent    ] = "%"   ,
    [ TOK_less       ] = "<"   ,
    [ TOK_greater    ] = ">"   ,
    [ TOK_equal      ] = "="   ,
    [ TOK_less_eq    ] = "<="  ,
    [ TOK_greater_eq ] = ">="  ,
    [ TOK_equal_eq   ] = "=="  ,
    [ TOK_bang_eq    ] = "!="  ,
    [ TOK_conj       ] = "e"   ,
    [ TOK_neg        ] = "não" ,
    [ TOK_disj       ] = "ou"  ,

    [ TOK_se        ] = "se"        ,
    [ TOK_seja      ] = "seja"      ,
    [ TOK_senao     ] = "senão"     ,
    [ TOK_escolha   ] = "escolha"   ,
    [ TOK_caso      ] = "caso"      ,
    [ TOK_padrao    ] = "padrão"    ,
    [ TOK_enquanto  ] = "enquanto"  ,
    [ TOK_estrutura ] = "estrutura" ,
    [ TOK_para      ] = "para"      ,
    [ TOK_cada      ] = "cada"      ,
    [ TOK_de        ] = "de"        ,
    [ TOK_ate       ] = "até"       ,
    [ TOK_passo     ] = "passo"     ,
    [ TOK_reverso   ] = "reverso"   ,
    [ TOK_pare      ] = "pare"      ,
    [ TOK_continue  ] = "continue"  ,
    [ TOK_retorne   ] = "retorne"   ,
    [ TOK_funcao    ] = "função"    ,
    [ TOK_externa   ] = "externa"   ,

    // Não são de fato usados em mensagens
    [ TOK_tipo_inteiro ] = "tipo inteiro"   ,
    [ TOK_tipo_real    ] = "tipo real"      ,
    [ TOK_tipo_logico  ] = "tipo logico"    ,
    [ TOK_tipo_texto   ] = "tipo texto"     ,
    [ TOK_tipo_carac   ] = "tipo caractere" ,
    [ TOK_erro         ] = "<erro>"         ,
};
