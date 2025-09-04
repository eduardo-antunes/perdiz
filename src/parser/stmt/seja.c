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

#include "sym.h"
#include "diag.h"
#include "tipos.h"
#include "parser.h"

#include "def/attr.h"
#include "def/valor.h"
#include "def/tokens.h"

#include "sym/env.h"
#include "ast/stmt.h"
#include "utils/ptr_vec.h"

// Processa uma única declaração na forma <identificador> [tipo] [= <valor>]
static Stmt *seja_decl(ParseState *p, bool global) {
    bool is_const = false;
    Loc name_loc = p->current_tok.loc;
    StringView name = parse_id(p, &is_const);
    if(name.text == NULL) return NULL;

    if(!is_const && global)
        diag_message_s(p->diags, name_loc, SEV_warning,
                "variáveis globais são uma péssima prática",
                "Prefira declarar somente constantes globais");
    CategoriaSym cat = is_const ? SYM_const : SYM_var;
    Symbol sym = env_resolve_current(&p->env, name);
    if(sym != NO_SYMBOL)
        diag_redeclaration(p->diags, name_loc, name, cat);

    if(p->current_tok.tipo != TOK_colon
            && p->current_tok.tipo != TOK_equal) {
        diag_unknown_type(p->diags, name_loc, name, cat);
        env_push_var(&p->env, name, TIPO_INVAL); // evita cascatas
        return NULL;
    }

    Loc tipo_loc;
    Tipo tipo = parse_tipo(p, &tipo_loc);
    // É possível omitir a expressão inicializadora, desde que se respeitem
    // certas condições. O tipo da variável deve ser ainda conhecido
    if(!parse_advance_if(p, TOK_equal)) {
        if(is_const) diag_message(p->diags, name_loc, SEV_error,
                    "constantes devem ser inicializadas quando declaradas");
        if(tipo_inval(tipo))
            // Informação de menos para a inferência do tipo
            diag_unknown_type(p->diags, name_loc, name, cat);
        Symbol sym = env_push_var(&p->env, name, tipo);
        return stmt_seja_new(&p->ast, sym, NULL);
    }

    ExprData expr_dat;
    Expr *expr = parse_expr(p, &expr_dat);
    if(!tipo_contains_init(tipo, expr_dat.tipo)) {
        diag_unexpected_type(p->diags, expr_dat, tipo);
        expr_dat.tipo = TIPO_INVAL; // para indicar o erro
    }
    // Anotações parciais vetoriais devem ter seu tipo completado
    else if(tipo_vetor_dinamico(tipo))
        tipo_vetor_cpy(&tipo, expr_dat.tipo);
    // Resta ainda um caso a checar: se o vetor tiver conteúdo inválido e o tipo
    // não tiver sido especificado. Exemplo: seja v = []
    if(tipo_inval(tipo) && (tipo_inval(expr_dat.tipo)
                || tipo_vetor_vazio(expr_dat.tipo))) {
        diag_unknown_type(p->diags, name_loc, name, cat);
        expr_dat.tipo = TIPO_INVAL;
    }

    tipo = tipo_inval(tipo) ? expr_dat.tipo : tipo;
    Valor val = VALOR_NULO;
    if(is_const) {
        if(!expr_dat.is_const)
            diag_message(p->diags, expr_dat.loc, SEV_error,
                    "esperava uma expressão constante");
        else val = valor_from_expr(expr);
    }

    // Criamos um novo símbolo no ambiente atual com o tipo da expressão
    // processada e retornamos a declaração
    sym = (val.tipo == VALOR_nulo)
        ? env_push_var(&p->env, name, tipo)
        : env_push_const(&p->env, name, tipo, val);
    return stmt_seja_new(&p->ast, sym, expr);
}

Stmt *parse_seja(ParseState *p, bool global, StmtData *data) {
    data->returns = false;
    parse_advance_tok(p); // consome 'seja'
    Stmt *declara = seja_decl(p, global);
    if(declara == NULL || !parse_advance_if(p, TOK_comma))
        return declara; // declaração seja simples

    // Declaração seja múltipla
    PtrVec *decls = ast_vec_new(&p->ast);
    ptr_vec_push(decls, declara);
    do {
        declara = seja_decl(p, global);
        if(declara == NULL) return NULL;
        ptr_vec_push(decls, declara);
    } while(parse_advance_if(p, TOK_comma));
    return stmt_block_noscope_new(&p->ast, decls);
}
