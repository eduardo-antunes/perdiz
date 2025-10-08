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

#include "ast.h"
#include "def/loc.h"
#include "string/view.h"
#include "sym.h"
#include "diag.h"
#include "tipos.h"
#include "parser.h"
#include "scanner.h"

#include "sym/env.h"
#include "def/tokens.h"

void parse_init(ParseState *p, const Config *config, StringRepo *str,
        DiagVec *diags, const char *source_code) {
    p->config = config;
    p->strings = str;
    p->diags = diags;

    p->func = NO_SYMBOL;
    p->loop_depth = 0;
    p->panic = false;

    tipo_arena_init(&p->tipos);
    env_init(&p->env);
    ast_init(&p->ast);
    scan_init(&p->scan, config, str, diags, source_code);
    p->current_tok.tipo = TOK_end;
}

void parse_free(ParseState *p) {
    tipo_arena_free(&p->tipos);
    env_free(&p->env);
    ast_free(&p->ast);
}

void parse_include(ParseState *p, const SymTable *tab) {
    env_include(&p->env, tab);
}

// -----------------------------------------------------------------------------

void parse_advance_tok(ParseState *p) {
    do p->current_tok = scan_token(&p->scan);
    while(p->current_tok.tipo == TOK_erro);
}

bool parse_advance_if(ParseState *p, TipoToken tok) {
    if(p->current_tok.tipo == tok) {
        parse_advance_tok(p); // consome token
        return true;
    }
    return false;
}

bool parse_advance_expect(ParseState *p, TipoToken tok) {
    if(!parse_advance_if(p, tok)) {
        if(!p->panic) diag_unexpected_tok(p->diags, p->current_tok, tok);
        p->panic = true;
        return false;
    }
    return true;
}

StringView parse_id(ParseState *p, bool *is_const) {
    return parse_id_msg(p, is_const, "um identificador");
}

StringView parse_id_msg(ParseState *p, bool *is_const, const char *err_msg) {
    if(p->current_tok.tipo != TOK_ident
            && p->current_tok.tipo != TOK_const) {
        if(!p->panic) diag_unexpected_tok_msg(p->diags,
                p->current_tok, err_msg);
        p->panic = true;
        return sv_init(NULL, 0);
    }
    if(is_const != NULL)
        *is_const = (p->current_tok.tipo == TOK_const);
    StringView name = p->scan.val.texto;
    parse_advance_tok(p); // consome identificador
    return name;
}

// -----------------------------------------------------------------------------

void *parse_delims(ParseState *p, TipoToken open_delim, TipoToken close_delim,
        ParseFn parse_contents, void *userdata, Loc *loc,
        const char *err_msg) {
    Loc open_loc = p->current_tok.loc;
    bool open = parse_advance_if(p, open_delim);
    if(!open) diag_unexpected_tok(p->diags, p->current_tok, open_delim);

    void *contents = parse_contents(p, userdata);
    if(open && loc != NULL) loc_extend(loc, open_loc);
    if(p->current_tok.tipo != close_delim) {
        if(open) diag_message(p->diags, open_loc, SEV_error, err_msg);
        else diag_unexpected_tok(p->diags, p->current_tok, close_delim);
    } else {
        if(loc != NULL) loc_extend(loc, p->current_tok.loc);
        parse_advance_tok(p); // consome delimitador de final
    }
    return contents;
}

bool parse_list(ParseState *p, TipoToken sep, TipoToken end,
        ParseFn parse_elem, void *userdata, Loc *loc) {
    bool first = true;
    while(p->current_tok.tipo != end
            && p->current_tok.tipo != TOK_end) {
        // Cada elemento após o primeiro é precedido pelo separador
        if(!first) {
            if(p->current_tok.tipo == sep && loc != NULL)
                loc_extend(loc, p->current_tok.loc);
            if(!parse_advance_expect(p, sep))
                return false;
        } else first = false;
        // Um separador sobressalente após o último elemento é aceito
        if(p->current_tok.tipo == end
                || p->current_tok.tipo == TOK_end) break;
        if(parse_elem(p, userdata) == NULL) return false;
    }
    return true;
}
