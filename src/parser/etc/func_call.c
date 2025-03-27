#include <stddef.h>

#include "parser.h"
#include "tokens.h"
#include "strings/view.h"

#include "tipos.h"
#include "symbols/env.h"
#include "symbols/params.h"

#include "ast/core.h"
#include "ast/lval.h"
#include "ast/func_call.h"

#include "utils.h"
#include "generic_vec.h"

#include "symbols/core.h"
#include "diagnostics/core.h"
#include "diagnostics/init_utils.h"

// Processa a lista de argumentos da chamada
static void parse_args(ParseState *p, const Params *params,
        FunCall call, Loc func_loc, ExprData *data) {
    bool first = true;
    size_t num_args = 0;
    while(p->current_tok.tipo != TOK_close_paren
            && p->current_tok.tipo != TOK_end) {
        if(!first) {
            // Todo elemento após o primeiro deve ser precedido por uma vírgula
            if(p->current_tok.tipo != TOK_comma) {
                if(!p->panic) diag_unexpected_tok(p->diagnostics,
                        p->current_tok, TOK_comma);
                p->panic = true;
                return;
            }
            parse_advance_tok(p); // consome ','
        } else first = false;

        // Processamento de cada argumento individual. Deve haver validação com
        // o tipo na assinatura da função, bem como se ele é esperado como
        // referência ou não
        ExprData arg_dat;
        bool ref = false;
        if(parse_advance_if(p, TOK_ampersand)) {
            ref = true;
            Lval *lval = parse_lvalue(p, &arg_dat);
            if(lval == NULL) return; // algo deu errado
            if(call.args != NULL) generic_vec_push(call.args, lval);
        } else {
            Expr *arg = parse_expr(p, &arg_dat);
            if(arg == NULL) return; // algo deu errado
            if(call.args != NULL) generic_vec_push(call.args, arg);
        }
        if(data != NULL) loc_extend(&data->loc, arg_dat.loc);
        Tipo esperado = (params != NULL) ?
            params_get_tipo(params, num_args)
            : TIPO_INVAL;
        if(!tipo_contains(esperado, arg_dat.tipo))
            diag_unexpected_type(p->diagnostics, arg_dat, esperado);
        if(!ref && params_is_ref(params, num_args))
            diag_message(p->diagnostics, arg_dat.loc, SEV_error,
                    "esperava uma referência nessa posição");

        num_args += 1;
    }
    if(params != NULL && num_args != params->count) {
        StringView name = env_get_name(&p->env, call.sym);
        diag_incorrect_arg_count(p->diagnostics, func_loc, name,
                params->count, num_args);
    }
}

FunCall parse_func_call(ParseState *p, Lval *name, Loc loc, ExprData *data) {
    const Params *params = NULL;
    FunCall call = { .sym = NO_SYMBOL, .args = NULL };
    Loc open_paren = p->current_tok.loc;
    if(data != NULL) {
        data->is_const = false;
        data->loc = loc;
    }
    parse_advance_tok(p); // consome '('
                          //
    // Sob as limitações atuais da linguagem (e isso não é algo que eu planejo
    // mudar no futuro), funções são representadas apenas por símbolos simples,
    // não podendo ser elementos de vetores nem campos de estruturas
    if(name->tipo != LVAL_symbol) {
        diag_message(p->diagnostics, loc, SEV_error,
                "esperava uma função nessa posição");
    } else {
        if(name->as.sym == NO_SYMBOL);
        else if(!env_is_func(&p->env, name->as.sym)) {
            diag_message(p->diagnostics, loc, SEV_error,
                    "esperava uma função nessa posição");
        } else {
            call.sym = name->as.sym;
            call.args = ast_vec_new(&p->ast);
            params = env_get_func_params(&p->env, call.sym);
            if(data != NULL) data->tipo = env_get_tipo(&p->env, call.sym);
        }
    }

    // Mesmo se a função não existir, processamos os argumentos
    parse_args(p, params, call, loc, data);
    if(p->current_tok.tipo != TOK_close_paren) {
        if(!p->panic) diag_message(p->diagnostics, open_paren, SEV_error,
                "parênteses aberto não foi fechado");
        p->panic = true;
    } else {
        if(data != NULL) loc_extend(&data->loc, p->current_tok.loc);
        parse_advance_tok(p); // consome ')'
    }
    return call;
}
