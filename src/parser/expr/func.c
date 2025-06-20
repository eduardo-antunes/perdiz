/*
#include <stddef.h>

#include "ast.h"
#include "sym.h"
#include "diag.h"
#include "tipos.h"
#include "parser.h"

#include "sym/env.h"
#include "sym/params.h"
#include "string/view.h"

#include "ast/call.h"
#include "ast/expr.h"

#include "def/loc.h"
#include "def/tokens.h"
#include "def/expr_data.h"

static Loc positional_arg(ParseState *p, StringView name,
        const Params *params, Args *args, int n, bool ok) {
    bool ref = false;
    Tipo esperado = TIPO_INVAL;
    if(n >= 0 && params != NULL) {
        ref = params_is_ref(params, n);
        esperado = params_get_tipo(params, n);
    }

    ExprData arg_dat;
    Loc arg_loc = p->current_tok.loc;
    if(parse_advance_if(p, TOK_ampersand) || tipo_vetor(esperado)) {
        Lval *arg = parse_lval(p, &arg_dat);
        if(arg == NULL) return arg_loc; // erro
        loc_extend(&arg_loc, arg_dat.loc);
        if(ok && !ref) diag_message(p->diags, arg_loc, SEV_error,
                "não esperava uma referência aqui");
        if(ok && args != NULL && n >= 0)
            args_set_ref(args, n, arg);

    } else {
        Expr *arg = parse_expr(p, &arg_dat);
        if(arg == NULL) return arg_loc; // erro
        loc_extend(&arg_loc, arg_dat.loc);
        if(ok && ref) diag_message_s(p->diags, arg_loc, SEV_error,
                "esperava uma referência aqui",
                "Utilize o operador '&' antes do argumento");
        if(ok && args != NULL && n >= 0)
            args_set_val(args, n, arg);
    }
    if(ok && !tipo_contains(esperado, arg_dat.tipo))
        diag_unexpected_type(p->diags, arg_dat, esperado);
    return arg_loc;
}

static Loc named_arg(ParseState *p, StringView name,
        const Params *params, Args *args, bool ok) {
    Loc loc = p->current_tok.loc;
    StringView param_name = p->scan.val.texto;

    int pos = -1;
    if(params != NULL) {
        pos = params_get_pos(params, param_name);
        if(pos < 0) diag_no_such_arg(p->diags, p->current_tok.loc,
                name, param_name);
    }
    parse_advance_tok(p); // consome identificador
    loc_extend(&loc, p->current_tok.loc);
    parse_advance_tok(p); // consome ':'
    Loc arg_loc = positional_arg(p, name, params, args, pos, ok);
    loc_extend(&loc, arg_loc);
    return loc;
}

static Loc parse_args(ParseState *p, StringView name,
        const Params *params, Args *args) {
    int num_args = 0;
    bool first = true, named = false;
    Loc open_paren = p->current_tok.loc, loc = open_paren;
    parse_advance_tok(p); // consome '('

    while(p->current_tok.tipo != TOK_close_paren
            && p->current_tok.tipo != TOK_end) {
        // Todo argumento após o primeiro deve ser precedido por vírgula
        if(!first) {
            if(!parse_advance_expect(p, TOK_comma))
                return loc; // erro
        } else first = false;
        // Vírgula sobressalente aceita
        if(p->current_tok.tipo == TOK_close_paren
                || p->current_tok.tipo == TOK_end)
            break;

        if(p->current_tok.tipo == TOK_ident
                || p->current_tok.tipo == TOK_const) {
            StringView name = parse_id(p, NULL);
        }

        if(p->next_tok.tipo != TOK_colon) {
            Loc arg_loc = positional_arg(p, name, params,
                    args, num_args, !named);
            if(named) diag_message_s(p->diags, arg_loc, SEV_error,
                    "argumento posicional após um argumento nomeado",
                    "Não há como saber a posição certa para ele");
            loc_extend(&loc, arg_loc);
        } else {
            named = true;
            Loc arg_loc = named_arg(p, name, params, args, true);
            loc_extend(&loc, arg_loc);
        }
        num_args += 1;
    }
    if(p->current_tok.tipo != TOK_close_paren) {
        diag_message(p->diags, open_paren, SEV_error,
                "parêntese aberto não foi fechado");
    } else {
        loc_extend(&loc, p->current_tok.loc);
        parse_advance_tok(p); // consome ')'
    }
    if(params != NULL && num_args != params->count)
        diag_wrong_arg_count(p->diags, loc, name,
                num_args, params->count);
    return loc;
}

Call parse_func(ParseState *p, ExprData *data) {
    Loc loc = p->current_tok.loc;
    const Params *params = NULL;
    Call call = { .sym = NO_SYMBOL, .args = ast_args_new(&p->ast) };

    CategoriaSym cat;
    StringView name = p->current_tok.as.texto;
    Symbol sym = env_resolve(&p->env, name);
    if(sym == NO_SYMBOL) {
        diag_undefined_ref(p->diags, loc, name, SYM_func);
    } else if((cat = env_get_categoria(&p->env, sym)) != SYM_func) {
        diag_not_func(p->diags, loc, name, cat);
    } else {
        call.sym = sym;
        params = env_get_func_params(&p->env, call.sym);
        args_vec_resize(call.args, params->count);
        if(data != NULL) data->tipo = env_get_tipo(&p->env, call.sym);
    }

    parse_advance_tok(p); // consome identificador
    // Mesmo se a função não existir ou sequer se tratar de uma função,
    // processamos a lista de argumentos
    Loc args_loc = parse_args(p, name, params, call.args);
    loc_extend(&loc, args_loc);
    if(data != NULL) {
        data->loc = loc;
        data->is_const = false;
    }
    return call;
}
*/
