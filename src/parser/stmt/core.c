#include "parser.h"
#include "tokens.h"

#include "ast/stmt.h"
#include "ast/func_call.h"

#include "diagnostics/core.h"
#include "diagnostics/init_utils.h"

// Processa atribuição de um espaço de memória
static Stmt *atrib(ParseState *p, Lval *lval, const ExprData *lval_data) {
    ExprData expr_data;
    parse_advance_tok(p); // consome '='
    Expr *expr = parse_expr(p, &expr_data);
    if(lval_data->is_const)
        diag_message(p->diagnostics, lval_data->loc, SEV_error,
                "tentativa inválida de alterar o valor de uma constante");
    else if(!tipo_contains(lval_data->tipo, expr_data.tipo))
        diag_unexpected_type(p->diagnostics, expr_data, lval_data->tipo);
    return stmt_atrib_new(&p->ast, lval, expr);
}

Stmt *parse_atrib_or_funcall(ParseState *p) {
    const char *err_msg = "uma atribuição ou chamada de função";
    if(p->current_tok.tipo != TOK_ident
            && p->current_tok.tipo != TOK_const) {
        if(!p->panic) diag_unexpected_tok_msg(p->diagnostics,
                p->current_tok, err_msg);
        p->panic = true;
        return NULL;
    }
    FunCall f;
    ExprData lval_data;
    Token id = p->current_tok;
    Lval *lval = parse_lvalue(p, &lval_data);
    if(lval == NULL) return NULL;
    switch(p->current_tok.tipo) {
        case TOK_equal:
            return atrib(p, lval, &lval_data);
        case TOK_open_paren:
            f = parse_func_call(p, lval, lval_data.loc, NULL);
            return stmt_func_call_new(&p->ast, f);

        default:
            if(!p->panic) diag_unexpected_tok_msg(p->diagnostics, id, err_msg);
            p->panic = true;
            return NULL;
    }
}
