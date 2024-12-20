#include "diagnostics/init_utils.h"

#include "symbols/core.h"
#include "symbols/env.h"
#include "tipos/arena.h"
#include "tipos/core.h"

#include "ast/expr/utils.h"

#include "loc.h"
#include "tokens.h"
#include "scanner.h"
#include "parser.h"

// Inicializa os metadados de uma expressão
static void expr_data_init(ExprData *data) {
    data->tipo = TIPO_INVALIDO;
    data->is_const = false;
}

// Processa uma expressão primária
static Expr *parse_primary_expr(ParseState *p, ExprData *data) {
    SymbolId sym;
    Loc open_delim;
    expr_data_init(data);

    Expr *expr = NULL;
    switch(p->current_tok.tipo) {
        // Literais simples
        case TOK_inteiro:
            data->tipo = tipo_basico_get(TB_inteiro);
            expr = expr_inteiro_new(&p->expr_ar, p->scan.last_integral);
            break;
        case TOK_real:
            data->tipo = tipo_basico_get(TB_real);
            expr = expr_real_new(&p->expr_ar, p->scan.last_real);
            break;
        case TOK_logico:
            data->tipo = tipo_basico_get(TB_logico);
            expr = expr_logico_new(&p->expr_ar, p->scan.last_integral != 0);
            break;
        case TOK_texto:
            data->tipo = tipo_basico_get(TB_texto);
            expr = expr_texto_new(&p->expr_ar, p->scan.last_texto);
            break;

        // Acesso a uma variável ou constante
        case TOK_const:
            data->is_const = true;
            // fallthrough
        case TOK_ident:
            sym = env_resolve(&p->env, p->scan.last_texto);
            if(sym == NO_SYMBOL) {
                // Referência a um símbolo indefinido (diagnóstico ainda não está pronto)
                /*diagnostic_push_undefined(p->diagnostics, p->current_tok.loc,*/
                /*        p->scan.last_texto, data->is_const);*/
            } else data->tipo = env_get_tipo(&p->env, sym);
            break;
    }

    return expr;
}
