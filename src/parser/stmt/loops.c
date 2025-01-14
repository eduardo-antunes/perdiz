#include "parser.h"

#include "tipos/core.h"
#include "ast/stmt/init_utils.h"
#include "diagnostics/init_utils.h"

Stmt *parse_enquanto(ParseState *p) {
    parse_advance_tok(p); // consome 'enquanto'
    ExprData cond_dat;
    Expr *cond = parse_expr(p, &cond_dat);
    if(cond == NULL) parse_sync_local(p); // recuperação
    else if(!tipo_contains_s(TIPO_logico, cond_dat.tipo))
        // Espera-se que a condição seja do tipo lógico
        diag_unexpected_type_sim(p->diagnostics, cond_dat, TIPO_logico);
    Stmt *body = parse_block_loop(p);
    return stmt_enquanto_new(&p->statements, cond, body);
}
