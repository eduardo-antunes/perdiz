#include "parser.h"
#include "tokens.h"

#include "tipos/core.h"
#include "tipos/arena.h"

#include "ast/stmt/init_utils.h"
#include "diagnostics/init_utils.h"

Stmt *parse_se(ParseState *p) {
    parse_advance_tok(p); // consome 'se'
    bool ok = true;
    ExprData cond_data;
    Expr *cond = parse_expr(p, &cond_data);
    if(cond == NULL) {
        parse_sync(p);
        ok = false;
    }
    // Espera-se que a condição seja do tipo lógico
    if(ok && !tipo_simples_compat(cond_data.tipo, TIPO_logico)) {
        diag_unexpected_type2(p->diagnostics, cond_data.loc, cond_data.tipo,
                tipo_simples_get(TIPO_logico));
    }
    Stmt *then_do = parse_block(p, BLOCO_LOCAL), *else_do = NULL;
    if(p->current_tok.tipo == TOK_senao) {
        parse_advance_tok(p); // consome 'senão'
        if(p->current_tok.tipo == TOK_se)
            // senão-se: o corpo do senão é um se independente
            else_do = parse_se(p);
        else else_do = parse_block(p, BLOCO_LOCAL);
    }
    return stmt_se_new(&p->stmts, cond, then_do, else_do);
}
