#include "diag.h"
#include "tipos.h"
#include "parser.h"

#include "def/attr.h"
#include "def/tokens.h"
#include "string/view.h"

// Processa uma atribuição apenas
static Stmt *parse_atrib(ParseState *p, StringView name,
        Loc name_loc, bool is_const) {
    ExprData lval_dat = {
        .loc = name_loc,
        .tipo = TIPO_INVAL,
        .is_const = is_const
    };
    Lval *lval = parse_lval_with(p, &lval_dat, name);
    if(!parse_advance_expect(p, TOK_equal))
        return NULL;

    ExprData rval_dat;
    Expr *rval = parse_expr(p, &rval_dat);
    if(lval_dat.is_const)
        diag_message(p->diags, lval_dat.loc, SEV_error,
                "não se pode atribuir um novo valor a uma constante");
    else if(!tipo_contains(lval_dat.tipo, rval_dat.tipo))
        diag_unexpected_type(p->diags, rval_dat, lval_dat.tipo);
    else if(tipo_vetor(rval_dat.tipo))
        diag_message_s(p->diags, rval_dat.loc, SEV_error,
                "não se pode atribuir um vetor a uma variável",
                "Literais de vetor só são válidos em declarações");

    return stmt_atrib_new(&p->ast, lval, rval);
}

Stmt *parse_atrib_func(ParseState *p, StmtData *data) {
    data->returns = false;
    bool is_const = false;
    Loc name_loc = p->current_tok.loc;
    StringView name = parse_id_msg(p, &is_const,
            "uma atribuição ou chamada de função");
    if(name.text == NULL) return NULL;
    if(p->current_tok.tipo == TOK_open_paren) {
        ExprData func_dat = { .loc = name_loc };
        Call call = parse_func(p, &func_dat, name);
        return stmt_func_new(&p->ast, call);
    }
    return parse_atrib(p, name, name_loc, is_const);
}
