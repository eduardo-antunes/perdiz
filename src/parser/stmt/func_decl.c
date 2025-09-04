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
#include "parser.h"
#include "tipos.h"

#include "sym/env.h"
#include "sym/func.h"

#include "def/attr.h"
#include "def/loc.h"
#include "def/tokens.h"

#include "ast/stmt.h"
#include "string/vec.h"
#include "string/view.h"
#include <stdio.h>

// Obtém um nome de parâmetro
StringView get_param_name(ParseState *p) {
    bool is_const = false;
    Loc name_loc = p->current_tok.loc;
    StringView name = parse_id(p, &is_const);
    if(is_const) diag_should_not_be_const(p->diags,
            name_loc, "parâmetro");
    return name;
}

// Adiciona um novo parâmetro na lista
static void add_param(ParseState *p, Params *params, StringView name,
        Loc name_loc, Tipo t, bool is_ref) {
    Symbol sym = env_resolve_current(&p->env, name);
    if(sym != NO_SYMBOL) {
        diag_redeclaration(p->diags, name_loc, name,
                env_get_categoria(&p->env, sym));
        return; // apenas a primeira declaração é considerada
    }
    if(params != NULL) params_push(params, name, t, is_ref);
}

// Checa se um parâmetro bate com a lista previamente declarada
static bool check_param(ParseState *p, Params *params,
        int pos, StringView name, Tipo t, bool is_ref) {
    if(params == NULL) return true;
    return pos == params_get_pos(params, name)
        && tipo_eq(params_get_tipo(params, pos), t)
        && params_is_ref(params, pos) == is_ref;
}

// Adiciona um parâmetro no ambiente
static void declare_param(ParseState *p, StringView name, Tipo t, bool is_ref) {
    if(!is_ref) env_push_var(&p->env, name, t);
    else env_push_ref(&p->env, name, t);
}

// -----------------------------------------------------------------------------

typedef struct {
    Params *params;
    int pos; // posição do parâmetro atual
    bool check, ok; // apenas checando ou modificando? checagem deu certo?
    bool variadic;
} ParamsData;

// Processa uma declaração de parâmetro individual
void *param_decl(ParseState *p, void *data_) {
    ParamsData *data = data_;
    Params *params = data->params;
    bool check = data->check, ok = data->ok;

    if(p->current_tok.tipo == TOK_star) {
        if(data->pos == 0)
            diag_message(p->diags, p->current_tok.loc, SEV_error,
                    "deve haver pelo menos um argumento antes de '*'");
        data->variadic = true;
        params_set_variadic(params);
        parse_advance_tok(p); // consome '*'
        return p;
    }

    bool many = false;
    bool err_var = false;
    Loc name_loc = p->current_tok.loc;
    StringView name = get_param_name(p);
    if(name.text == NULL) return NULL; // erro
    if(data->variadic) {
        diag_message(p->diags, name_loc, SEV_error,
                "não pode haver nenhum argumento após '*'");
        err_var = true;
    }

    // Pode ser que hajam múltiplos parâmetros de mesmo tipo aqui
    StringVec names;
    LocVec name_locs;
    loc_vec_init(&name_locs);
    string_vec_init(&names);

    if(parse_advance_if(p, TOK_comma)) {
        many = true;
        do {
            Loc name_loc = p->current_tok.loc;
            StringView name = get_param_name(p);
            if(name.text == NULL) return NULL; // erro
            if(!err_var && data->variadic) {
                diag_message(p->diags, name_loc, SEV_error,
                        "não pode haver nenhum argumento após '*'");
                err_var = true;
            }

            string_vec_push(&names, name);
            loc_vec_push(&name_locs, name_loc);
        } while(parse_advance_if(p, TOK_comma));
    }

    bool ref;
    Loc tipo_loc;
    Tipo t = parse_tipo_param(p, &tipo_loc, &ref);
    if(tipo_inval(t))
        diag_unexpected_tok_msg(p->diags, p->current_tok,
                "uma anotação de tipo parcial ou completa");
    if(ref && tipo_vetor(t)) {
        diag_message_s(p->diags, tipo_loc, SEV_hint,
                "operador '&' redundante",
                "Vetores são sempre passados por referência");
        ref = false; // vetores vão para a tabela como não referência
    }
    if(!check) add_param(p, params, name, name_loc, t, ref);
    else if(check && ok)
        data->ok = check_param(p, params, data->pos, name, t, ref);
    declare_param(p, name, t, ref);
    data->pos += 1;
    if(!many) return p; // sem mais nomes

    for(int i = 0; i < names.count; ++i) {
        if(!check) add_param(p, params, names.contents[i],
                name_locs.contents[i], t, ref);
        else if(check && ok)
            data->ok = check_param(p, params, data->pos,
                    names.contents[i], t, ref);
        declare_param(p, names.contents[i], t, ref);
        data->pos += 1;
    }
    loc_vec_free(&name_locs);
    string_vec_free(&names);
    return p;
}

// Processa os parâmetros de uma função
void *parse_params(ParseState *p, void *data_) {
    parse_list(p, TOK_comma, TOK_close_paren,
            param_decl, data_, NULL);
    return NULL; // não importa
}

// -----------------------------------------------------------------------------

Stmt *parse_func_decl(ParseState *p, StmtData *data) {
    data->returns = false;
    parse_advance_tok(p); // consome 'função'
    bool externa = parse_advance_if(p, TOK_externa);

    bool is_const = false;
    Loc name_loc = p->current_tok.loc;
    StringView name = parse_id(p, &is_const);
    if(name.text == NULL) return NULL;
    if(is_const) diag_should_not_be_const(p->diags,
            name_loc, "função");

    bool check = false, ok = true;
    Symbol sym = env_resolve(&p->env, name);
    if(sym != NO_SYMBOL) {
        CategoriaSym cat = env_get_categoria(&p->env, sym);
        if(cat != SYM_func) {
            diag_redeclaration(p->diags, name_loc, name,
                    env_get_categoria(&p->env, sym));
            sym = NO_SYMBOL; // evita alterar o símbolo pré-existente
        } else check = true;
    } else sym = env_push_func(&p->env, name, name_loc);


    // Processamento da lista de parâmetros
    env_enter_new_scope(&p->env);
    Params *params = env_get_func_params(&p->env, sym);
    ParamsData aux = {
        .params = params,
        .pos = 0,
        .check = check,
        .ok = true,
        .variadic = false,
    };
    parse_delims(p,
            TOK_open_paren, TOK_close_paren,
            parse_params, &aux, NULL,
            "parêntese aberto não foi fechado");
    ok = aux.ok;
    if(check) {
        int n = params_get_count(params);
        if(n != aux.pos) ok = false;
    }

    // Processamento do tipo de retorno
    Loc retorno_loc;
    Tipo retorno = parse_opt_tipo(p, &retorno_loc);
    if(!check) env_set_tipo(&p->env, sym, retorno);
    else if(!tipo_contains(env_get_tipo(&p->env, sym), retorno)) ok = false;

    if(check && !ok) diag_incomp_redecl(p->diags, name_loc, name);

    // Pode ser que tenhamos apenas uma declaração, em vez de uma definição de
    // função. Isso é indicado pela omissão do corpo
    if(p->current_tok.tipo != TOK_open_curly) {
        env_exit_current_scope(&p->env);
        if(externa) env_func_set_impl(&p->env, sym);
        return stmt_func_decl_new(&p->ast, sym, NULL);
    }

    // Finalmente, processamos o corpo da função. Verificamos aqui se ela tem
    // ou não retorno, utilizando o atributo sintetizado returns
    p->func = sym; // permite validar o tipo do retorno
    StmtData body_dat;
    Stmt *body = parse_block_noscope(p, &body_dat);
    if(!body_dat.returns && !tipo_contains_s(TIPO_vazio, retorno))
        diag_missing_return(p->diags, name_loc, name);

    // É um erro associar um novo corpo a uma função que já possui um
    if(externa || env_func_is_impl(&p->env, sym))
        diag_incomp_redecl(p->diags, name_loc, name);
    else env_func_set_impl(&p->env, sym);

    env_exit_current_scope(&p->env);
    p->func = NO_SYMBOL;
    return stmt_func_decl_new(&p->ast, sym, body);
}

// -----------------------------------------------------------------------------

Stmt *parse_retorne(ParseState *p, StmtData *data) {
    data->returns = true;
    Loc ret_loc = p->current_tok.loc;
    parse_advance_tok(p); // consome 'retorne'
    Tipo esperado = env_get_tipo(&p->env, p->func);

    ExprData ret_dat;
    Expr *ret = parse_optexpr(p, &ret_dat);
    if(ret != NULL) {
        // O tipo da expressão sendo retornada está correto?
        if(!tipo_contains(esperado, ret_dat.tipo)) {
            StringView name = env_get_name(&p->env, p->func);
            diag_wrong_return(p->diags, ret_dat.loc,
                    name, ret_dat.tipo, esperado);
        }
        return stmt_retorne_new(&p->ast, ret);
    }
    // Expressão foi omitida. A função tem retorno vazio?
    if(!tipo_contains_s(TIPO_vazio, esperado)) {
        StringView name = env_get_name(&p->env, p->func);
        diag_wrong_return(p->diags, ret_loc,
                name, tipo_simples_new(TIPO_vazio), esperado);
    }

    return stmt_retorne_new(&p->ast, NULL);
}
