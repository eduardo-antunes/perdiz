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

// Tenho motivos para acreditar que esse é o tipo mais complicado de expressão,
// por conta do suporte a recursos sofisticados como argumentos nomeados

#include <stddef.h>

#include "ast.h"
#include "sym.h"
#include "diag.h"
#include "tipos.h"
#include "parser.h"

#include "sym/env.h"
#include "sym/func.h"
#include "string/view.h"

#include "ast/call.h"
#include "ast/expr.h"

#include "def/loc.h"
#include "def/attr.h"
#include "def/tokens.h"

typedef struct {
    StringView name; // nome da função
    const Params *params;
    Args *args;
    Loc *loc;

    int i; // posição do parâmetro ao qual corresponde o argumento atual
    int num_args; // total de argumentos já processados

    // Indica se params e args são não nulos e também se a posição i é válida.
    // Assim sendo, checar o campo ok é provavelmente o aspecto mais importante
    // das funções abaixo
    bool ok;
    bool named_arg; // um argumento nomeado já apareceu?
    bool variadic;
} ArgsUserdata;

// -----------------------------------------------------------------------------

// Valida o argumento posicional dado e insere-o na lista de argumentos
static void finish_positional_arg(ParseState *p, ArgsUserdata *data,
        void *arg, ExprData arg_dat, Loc arg_loc, bool is_ref) {
    if(data->named_arg) {
        diag_message_s(p->diags, arg_loc, SEV_error,
                "argumento posicional após um argumento nomeado",
                "Não há como saber a posição certa para ele");
        data->ok = false;
    }
    if(data->ok && !params_is_variadic(data->params)
            && data->i >= params_get_count(data->params))
        data->ok = false;
    if(!data->ok) return;
    Tipo t = params_get_tipo(data->params, data->i);
    bool should_be_ref = params_is_ref(data->params, data->i);

    // Diagnósticos para casos de erro em geral
    if(is_ref && !should_be_ref) diag_message(p->diags, arg_loc,
            SEV_error, "não esperava uma referência nessa posição");
    else if(!is_ref && should_be_ref) diag_message_s(p->diags, arg_loc,
            SEV_error, "esperava uma referência nessa posição",
            "Utilize o operador '&' para criar referências");
    if(!tipo_contains(t, arg_dat.tipo))
        diag_unexpected_type(p->diags, arg_dat, t);

    // Inserção do argumento processado na lista final
    if(data->variadic) args_increase(data->args);
    if(is_ref) args_set_ref(data->args, data->i, arg);
    else args_set_val(data->args, data->i, arg);
    data->i += 1; // para o próximo pos. arg.
}

// Processa um argumento posicional que começa com um identificador
static Loc positional_arg_with(ParseState *p, ArgsUserdata *data,
        StringView name, Loc name_loc, bool is_const) {
    // Não pode ser uma referência, pois não começa com '&'
    ExprData arg_dat = {
        .loc = name_loc,
        .tipo = TIPO_INVAL,
        .is_const = is_const,
    };
    Expr *arg = parse_expr_with(p, &arg_dat, name);
    if(arg == NULL) return arg_dat.loc;
    finish_positional_arg(p, data, arg, arg_dat, arg_dat.loc, false);
    return arg_dat.loc;
}

// Processa um argumento posicional qualquer
static Loc positional_arg(ParseState *p, ArgsUserdata *data) {
    void *arg;
    bool is_ref;
    ExprData arg_dat;
    Loc arg_loc = p->current_tok.loc;
    if(parse_advance_if(p, TOK_ampersand)) {
        // Argumento foi passado por referência => lvalue
        is_ref = true;
        arg = parse_lval(p, &arg_dat);
        loc_extend(&arg_loc, arg_dat.loc);
        if(arg == NULL) return arg_loc;
    } else {
        // Argumento foi passado por valor => expressão
        is_ref = false;
        arg = parse_expr(p, &arg_dat);
        loc_extend(&arg_loc, arg_dat.loc);
        if(arg == NULL) return arg_loc;
    }
    finish_positional_arg(p, data, arg, arg_dat, arg_loc, is_ref);
    return arg_loc;
}

// -----------------------------------------------------------------------------

// Processa um argumento nomeado
static Loc named_arg(ParseState *p, ArgsUserdata *data, StringView name,
        Loc name_loc) {
    // Antes de mais nada, devemos encontrar a posição a qual esse parâmetro
    // corresponde. Se não corresponder a nenhuma, temos um erro
    if(data->ok) {
        data->i = params_get_pos(data->params, name);
        if(data->i < 0) {
            diag_no_such_arg(p->diags, name_loc, data->name, name);
            data->ok = false;
        }
    }
    Loc arg_loc = name_loc;
    loc_extend(&arg_loc, p->current_tok.loc);
    parse_advance_tok(p); // consome '='

    data->named_arg = false; // evita que positional_arg reclame
    Loc loc = positional_arg(p, data);
    loc_extend(&arg_loc, loc);
    // Sinaliza que já houveram argumentos nomeados
    data->named_arg = true;
    return arg_loc;
}

// -----------------------------------------------------------------------------

// Processa um argumento qualquer
static void *parse_arg(ParseState *p, void *data_) {
    Loc arg_loc;
    ArgsUserdata *data = data_;
    if(p->current_tok.tipo == TOK_ident || p->current_tok.tipo == TOK_const) {
        bool is_const = false;
        Loc name_loc = p->current_tok.loc;
        StringView name = parse_id(p, &is_const);

        arg_loc = (p->current_tok.tipo == TOK_equal)
            // Possibilidade #1: argumento nomeado => named_arg
            ? named_arg(p, data, name, name_loc)
            // Possibilidade #2: argumento posicional que simplesmente começou
            // com um identificador => positional_arg_with
            : positional_arg_with(p, data, name, name_loc, is_const);
    } else {
        // Possibilidade #3: argumento posicional qualquer => positional_arg
        arg_loc = positional_arg(p, data);
    }
    data->num_args += 1;
    loc_extend(data->loc, arg_loc);
    return p->panic ? NULL : data;
}

// Processa uma lista de argumentos
static void *parse_args(ParseState *p, void *data_) {
    ArgsUserdata *data = data_;
    if(data->ok)
        // Vetor de argumentos deve ter o tamanho adequado para comportar
        // todos os parâmetros da função, por razões óbvias
        args_vec_resize(data->args, params_get_count(data->params));
    parse_list(p, TOK_comma, TOK_close_paren,
            parse_arg, data_, data->loc);
    return data->args;
}

// -----------------------------------------------------------------------------

Call parse_func(ParseState *p, ExprData *data, StringView name) {
    bool ok = false;
    CategoriaSym cat;
    Symbol sym = env_resolve(&p->env, name);
    if(sym == NO_SYMBOL)
        diag_undefined_ref(p->diags, data->loc, name, SYM_func);
    else if((cat = env_get_categoria(&p->env, sym) != SYM_func))
        diag_not_func(p->diags, data->loc, name, cat);
    else ok = true;

    // Mesmo se a função não existir ou sequer se tratar de uma função,
    // processamos a lista de argumentos
    ArgsUserdata u = {
        .name = name,
        .params = ok ? env_get_func_params(&p->env, sym) : NULL,
        .args = ok ? ast_args_new(&p->ast) : NULL,
        .loc = &data->loc,
        .i = 0, .num_args = 0,
        .ok = ok, .named_arg = false,
    };
    u.variadic = ok ? params_is_variadic(u.params) : false;
    Args *args = parse_delims(p,
            TOK_open_paren, TOK_close_paren,
            parse_args, &u, &data->loc,
            "parêntese aberto não foi fechado");
    if(ok) {
        int num_args = u.num_args;
        int expected_args = params_get_count(u.params);
        if(!u.variadic && num_args != expected_args)
            diag_wrong_arg_count(p->diags, data->loc, name,
                    num_args, expected_args);
        if(u.variadic && num_args < expected_args)
            diag_wrong_arg_count(p->diags, data->loc, name,
                    num_args, expected_args);
    }
    data->is_const = false;
    data->tipo = env_get_tipo(&p->env, sym);
    return (Call){ .sym = sym, .args = args };
}
