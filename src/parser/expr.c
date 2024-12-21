#include <assert.h>

#include "loc.h"
#include "tokens.h"
#include "scanner.h"
#include "parser.h"

#include "ast/expr/extra.h"
#include "ast/expr/init_utils.h"

#include "diagnostics/core.h"
#include "diagnostics/init_utils.h"

#include "symbols/core.h"
#include "symbols/env.h"

#include "tipos/arena.h"
#include "tipos/core.h"

// Inicializa os metadados de uma expressão
static void expr_data_init(ExprData *data, Loc loc) {
    data->tipo = TIPO_INVALIDO;
    data->is_const = false;
    data->loc = loc;
}

// Processa uma expressão primária
static Expr *primary_expr(ParseState *p, ExprData *data) {
    SymbolId sym;
    Loc open_delim;
    expr_data_init(data, p->current_tok.loc);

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
                // Referência a um símbolo indefinido
                diag_undefined_ref(p->diagnostics, p->current_tok.loc,
                        p->scan.last_texto, data->is_const);
            } else data->tipo = env_get_tipo(&p->env, sym);
            expr = expr_sym_new(&p->expr_ar, sym);
            break;

        // Expressão entre parênteses (alta precedência)
        case TOK_open_paren:
            open_delim = p->current_tok.loc;
            parse_advance_tok(p); // consome '('
            expr = parse_expr(p, data);
            if(expr == NULL) return NULL;
            if(p->current_tok.tipo != TOK_close_paren) {
                // Parênteses não balanceados...
                p->panic = true;
                diag_message(p->diagnostics, open_delim, SEV_error,
                        "parêntese aberto não foi fechado");
                return NULL;
            }
            // Calculamos a localização da expressão final combinando as
            // localizações dos parênteses com a da expressão interna
            add_locations(&open_delim, data->loc);
            add_locations(&open_delim, p->current_tok.loc);
            data->loc = open_delim;
            break;

        default:
            // Erro: token inesperado...
            p->panic = true;
            diag_unexpected_tok_msg(p->diagnostics, p->current_tok,
                    "um valor ou expressão entre parênteses");
            return NULL;
    }
    assert(expr != NULL && "[?] Valor de expressão não foi inicializado");
    parse_advance_tok(p); // consumimos o token aceito
    return expr;
}

static Expr *unary_expr(ParseState *p, ExprData *data) {
    UnOp op;
    ExprData rhs_dat;
    switch(p->current_tok.tipo) {
        case TOK_plus:  op = UNOP_mais;    break;
        case TOK_minus: op = UNOP_menos;   break;
        case TOK_neg:   op = UNOP_negacao; break;
        default:
            return primary_expr(p, data); // não é expressão unária
    }
    data->loc = p->current_tok.loc;
    parse_advance_tok(p); // consome operador unário
    // Expressão unária interna (associatividade pela direita)
    Expr *rhs = unary_expr(p, &rhs_dat);
    if(rhs == NULL) return NULL;

    // TODO verificação de tipo
    add_locations(&data->loc, rhs_dat.loc);
    return expr_unaria_new(&p->expr_ar, op, rhs);
}

Expr *parse_expr(ParseState *p, ExprData *data) {
    return unary_expr(p, data);
}
