#include <stddef.h>

#include "diagnostics/core.h"
#include "parser.h"
#include "strings/view.h"
#include "tokens.h"

#include "tipos/core.h"
#include "symbols/env.h"
#include "symbols/params.h"

#include "ast/core.h"
#include "ast/lval.h"
#include "ast/func_call.h"

#include "utils.h"
#include "generic_vec.h"

#include "symbols/core.h"
#include "diagnostics/init_utils.h"

// Processa a lista de argumentos da chamada
static void parse_args(ParseState *p, const Params *params,
        FunCall res, Loc func_loc) {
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
        // o tipo na assinatura da função. NOTA apenas argumentos posicionais
        // por enquanto
        ExprData arg_dat;
        Expr *arg = parse_expr(p, &arg_dat);
        Tipo esperado = (params != NULL) ?
            params_get_tipo(params, num_args)
            : TIPO_INVAL;
        if(!tipo_contains(esperado, arg_dat.tipo))
            diag_unexpected_type(p->diagnostics, arg_dat, esperado);

        if(res.args != NULL) generic_vec_push(res.args, arg);
        num_args += 1;
    }
    if(params != NULL && num_args != params->count) {
        StringView name = env_get_name(&p->env, res.sym);
        diag_incorrect_arg_count(p->diagnostics, func_loc, name,
                params->count, num_args);
    }
}

FunCall parse_func_call(ParseState *p, Lval *lval, Loc lval_loc) {
    const Params *params = NULL;
    FunCall res = { .sym = NO_SYMBOL, .args = NULL };

    parse_advance_tok(p); // consome '('
    // Sob as limitações atuais da linguagem (e isso não é algo que eu planejo
    // mudar no futuro), funções são representadas apenas por símbolos simples,
    // não podendo ser elementos de vetores nem campos de estruturas
    if(lval->tipo != LVAL_symbol) {
        diag_message(p->diagnostics, lval_loc, SEV_error,
                "esperava uma função nessa posição");
    } else {
        res.sym = lval->as.sym;
        if(res.sym == NO_SYMBOL);
        else if(!env_is_func(&p->env, res.sym)) {
            diag_message(p->diagnostics, lval_loc, SEV_error,
                    "esperava uma função nessa posição");
        } else {
            res.args = ast_vec_new(&p->ast);
            params = env_get_func_params(&p->env, res.sym);
        }
    }

    // Mesmo se a função não existir, processamos os argumentos
    parse_args(p, params, res, lval_loc);
    parse_advance_expect(p, TOK_close_paren);
    return res;
}
