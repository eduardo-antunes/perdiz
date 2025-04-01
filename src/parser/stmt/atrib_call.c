#include "utils.h"
#include "tipos.h"
#include "parser.h"
#include "tokens.h"

#include "ast/stmt.h"
#include "ast/expr.h"
#include "ast/lval.h"
#include "diag/core.h"

// Processa uma atribuição
static Stmt *parse_atrib(ParseState *p) {
    ExprData lval_dat;
    Lval *lval = parse_lval(p, &lval_dat);
    if(!parse_advance_expect(p, TOK_equal))
        return NULL;

    ExprData rval_dat;
    Expr *rval = parse_expr(p, &rval_dat);
    if(lval_dat.is_const)
        diag_message(p->diagnostics, lval_dat.loc, SEV_error,
                "não se pode atribuir um novo valor a uma constante");
    else if(!tipo_contains(lval_dat.tipo, rval_dat.tipo))
        diag_unexpected_type(p->diagnostics, rval_dat, lval_dat.tipo);
    return stmt_atrib_new(&p->ast, lval, rval);
}

Stmt *parse_atrib_or_call(ParseState *p) {
    if(p->current_tok.tipo != TOK_ident
            && p->current_tok.tipo != TOK_const) {
        if(!p->panic) diag_unexpected_tok_msg(p->diagnostics,
                p->current_tok, "uma atribuição ou chamada de função");
        p->panic = true;
        return NULL;
    }
    if(p->next_tok.tipo == TOK_open_paren) {
        FunCall call = parse_call(p, NULL);
        return stmt_func_call_new(&p->ast, call);
    }
    return parse_atrib(p);
}
