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

#include "diag.h"
#include "parser.h"

#include "def/attr.h"
#include "def/loc.h"
#include "utils/ptr_vec.h"

typedef struct {
    PtrVec *elems; // lista de elementos
    Loc *loc;  // localização do vetor
    Tipo tipo; // tipo interno
    int i;     // índice do elemento atual
    bool ok;   // tudo bem?
} VetorUserdata;

// Processa um elemento de um vetor
static void *vetor_elem(ParseState *p, void *data_) {
    VetorUserdata *data = data_;
    ExprData val_dat;
    Expr *val = parse_expr(p, &val_dat);
    if(val == NULL) return NULL;
    if(data->i == 0) {
        // O primeiro valor do vetor define qual tipo será esperado dos
        // demais itens. NOTA qualquer erro de tipagem é reportado e desliga
        // a verificação, para evitar cascatas
        data->tipo = val_dat.tipo;
        if(tipo_inval(data->tipo))
            data->ok = true;
    } else {
        if(!data->ok && !tipo_inval(val_dat.tipo)
                && !tipo_contains(data->tipo, val_dat.tipo)) {
            data->ok = true;
            diag_unexpected_type(p->diags, val_dat, data->tipo);
        }
    }
    loc_extend(data->loc, val_dat.loc);
    ptr_vec_push(data->elems, val);
    data->i += 1;
    return val;
}

// Processa os conteúdos de um vetor
static void *vetor_contents(ParseState *p, void *data_) {
    ExprData *data = data_;
    VetorUserdata u = {
        .elems = ast_vec_new(&p->ast),
        .loc = &data->loc,
        .tipo = TIPO_INVAL,
        .i = 0, .ok = true,
    };
    bool ok = parse_list(p,
            TOK_comma, TOK_close_square,
            vetor_elem, &u, &data->loc);
    if(!ok) return NULL;
    // Se o tipo interno é simples, um tipo vetorial simples é usado
    data->tipo = (u.tipo.cat == CAT_simples)
        ? tipo_vs_new(u.tipo.as.simples, u.i)
        : tipo_vetor_new(&p->tipos, u.tipo, u.i);
    data->is_const = false; // não é considerado constante
    return expr_vetor_new(&p->ast, u.elems);
}

Expr *parse_vetor(ParseState *p, ExprData *data) {
    return parse_delims(p,
            TOK_open_square, TOK_close_square,
            vetor_contents, data, &data->loc,
            "colchete aberto não foi fechado");
}
