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

#include "def/attr.h"
#include "sym.h"
#include "diag.h"
#include "sym/env.h"
#include "tipos.h"
#include "parser.h"

#include "ast/stmt.h"
#include "def/tokens.h"
#include "tipos/fields.h"

#include "string/vec.h"
#include "string/view.h"

// Obtém o nome de um campo
static StringView get_field_name(ParseState *p) {
    bool is_const = false;
    Loc name_loc = p->current_tok.loc;
    StringView name = parse_id(p, &is_const);
    if(is_const) diag_should_not_be_const(p->diags,
            name_loc, "campo de estrutura");
    return name;
}

// Adiciona um novo campo
static void add_field(Fields *fs, DiagVec *diags,
        StringView name, Loc name_loc, Tipo t) {
    Field f = fields_resolve(fs, name);
    if(f != NO_FIELD) {
        diag_redeclaration(diags, name_loc, name, SYM_var);
        return; // apenas a primeira declaração é considerada
    }
    fields_push(fs, name, t);
}

// -----------------------------------------------------------------------------

// Processa uma declaração de campo
static bool estrut_field_decl(ParseState *p, Fields *fs) {
    bool many = false;
    Loc name_loc = p->current_tok.loc;
    StringView name = get_field_name(p);
    if(name.text == NULL) return false;

    // Podem haver múltiplos nomes com o mesmo tipo em uma declaração
    StringVec names;
    LocVec name_locs;
    string_vec_init(&names);
    loc_vec_init(&name_locs);
    if(parse_advance_if(p, TOK_comma)) {
        many = true;
        do {
            Loc name_loc = p->current_tok.loc;
            StringView name = get_field_name(p);
            if(name.text == NULL) return false;
            string_vec_push(&names, name);
            loc_vec_push(&name_locs, name_loc);
        } while(parse_advance_if(p, TOK_comma));
    }

    Loc tipo_loc;
    Tipo tipo = parse_tipo(p, &tipo_loc);
    if(tipo_inval(tipo) || tipo_vetor_dinamico(tipo)) {
        if(!p->panic) diag_unexpected_tok_msg(p->diags, p->current_tok,
                "uma anotação de tipo válida e completa");
        p->panic = true;
    }
    add_field(fs, p->diags, name, name_loc, tipo);
    if(!many) return true; // não há mais campos
    for(int i = 0; i < names.count; ++i)
        add_field(fs, p->diags, names.contents[i],
                name_locs.contents[i], tipo);
    string_vec_free(&names);
    loc_vec_free(&name_locs);
    return true;
}

// Processa os conteúdos da declaração de uma estrutura
void *estrut_decl_contents(ParseState *p, void *data_) {
    Fields *fs = data_;
    while(p->current_tok.tipo != TOK_close_curly
            && p->current_tok.tipo != TOK_end
            && estrut_field_decl(p, fs)) {
        // Sincronização simples em caso de erro
        while(p->panic) {
            switch(p->current_tok.tipo) {
            case TOK_ident:
            case TOK_const:
            case TOK_close_curly:
            case TOK_end:
                p->panic = false;
                break;
            default:
                parse_advance_tok(p);
            }
        }
    }
    return NULL; // não importa
}

// -----------------------------------------------------------------------------

Stmt *parse_estrut_decl(ParseState *p, StmtData *data) {
    data->returns = false;
    parse_advance_tok(p); // consome 'estrutura'
    bool is_const = false;
    Loc name_loc = p->current_tok.loc;
    StringView name = parse_id(p, &is_const);
    if(name.text == NULL) return NULL;
    if(is_const) diag_should_not_be_const(p->diags,
            name_loc, "estrutura");

    Tipo tipo = tipo_estrutura_new(&p->tipos, name);
    Fields *fs = tipo_estrutura_fields(tipo);
    parse_delims(p,
            TOK_open_curly, TOK_close_curly,
            estrut_decl_contents, fs, NULL,
            "chave aberta não foi fechada");
    Symbol sym = env_push_tipo(&p->env, name, tipo);
    return stmt_estrut_new(&p->ast, sym);
}
