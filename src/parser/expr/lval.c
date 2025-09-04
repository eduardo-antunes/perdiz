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

#include <stdbool.h>

#include "sym.h"
#include "diag.h"
#include "tipos.h"
#include "parser.h"

#include "def/loc.h"
#include "def/attr.h"
#include "def/valor.h"
#include "def/tokens.h"

#include "sym/env.h"
#include "string/view.h"
#include "tipos/fields.h"

#include "ast/lval.h"

// Processa uma referência consistindo em um único símbolo
static Lval *sym_lval(ParseState *p, ExprData *data, StringView name) {
    Symbol sym = env_resolve(&p->env, name);
    if(sym == NO_SYMBOL) {
        // Referência a um símbolo indefinido
        diag_undefined_ref(p->diags, data->loc,
                name, data->is_const ? SYM_const : SYM_var);
        data->tipo = TIPO_INVAL;
        // Para previnir cascatas de erros relacionadas ao mesmo símbolo,
        // nós o declaramos no escopo atual com tipo inválido
        env_push_var(&p->env, name, TIPO_INVAL);
    } else data->tipo = env_get_tipo(&p->env, sym);
    return lval_sym_new(&p->ast, sym);
}

// Processa um acesso a vetor
static Lval *arr_lval(ParseState *p, ExprData *data, Lval *base) {
    ExprData index_dat = { .loc = p->current_tok.loc };
    Expr *index = parse_delims(p,
            TOK_open_square, TOK_close_square,
            (ParseFn)parse_optexpr, &index_dat, &index_dat.loc,
            "colchete aberto não foi fechado");
    if(index == NULL) return NULL;

    if(!tipo_vetor(data->tipo))
        diag_unexpected_type_msg(p->diags, *data, "um vetor qualquer");
    else if(!tipo_contains_s(TIPO_inteiro, index_dat.tipo))
        diag_unexpected_type_sim(p->diags, index_dat, TIPO_inteiro);
    else if(index_dat.is_const) {
        int tam = tipo_vetor_tam(data->tipo);
        if(index->as.inteiro < 0 || (tam >= 0 && index->as.inteiro >= tam))
            diag_out_of_bounds(p->diags, index_dat.loc, tam);
    }

    loc_extend(&data->loc, index_dat.loc);
    data->tipo = tipo_interno(data->tipo);
    return lval_arr_new(&p->ast, base, index);
}

// Processa um acesso a um campo de estrutura
static Lval *estrut_lval(ParseState *p, ExprData *data, Lval *base) {
    parse_advance_tok(p); // consome '.'
    Loc field_loc = p->current_tok.loc;
    StringView field_name = parse_id(p, NULL);
    if(field_name.text == NULL) return NULL;

    Tipo estrutura = data->tipo;
    if(!tipo_estrut(estrutura))
        diag_unexpected_type_msg(p->diags, *data,
                "uma estrutura qualquer");

    Field campo = NO_FIELD;
    Fields *fs = tipo_estrutura_fields(estrutura);
    if(fs != NULL) {
        campo = fields_resolve(fs, field_name);
        if(campo == NO_FIELD) {
            diag_no_such_field(p->diags, field_loc,
                    tipo_estrutura_name(estrutura), field_name);
            data->tipo = TIPO_INVAL;
        } else data->tipo = fields_get_tipo(fs, campo);
    } else data->tipo = TIPO_INVAL;

    loc_extend(&data->loc, field_loc);
    return lval_estrut_new(&p->ast, base, campo);
}

// -----------------------------------------------------------------------------

Lval *parse_lval(ParseState *p, ExprData *data) {
    data->tipo = TIPO_INVAL;
    data->loc = p->current_tok.loc;
    StringView name = parse_id(p, &data->is_const);
    if(name.text == NULL) return NULL;
    return parse_lval_with(p, data, name);
}

Lval *parse_lval_with(ParseState *p, ExprData *data, StringView name) {
    bool done = false;
    Lval *base = sym_lval(p, data, name);
    while(!done) {
        switch(p->current_tok.tipo) {
        case TOK_open_square: base = arr_lval(p, data, base); break;
        case TOK_dot: base = estrut_lval(p, data, base); break;
        default: done = true;
        }
    }
    return base;
}
