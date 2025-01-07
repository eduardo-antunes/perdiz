#include "parser.h"
#include "tokens.h"

#include "tipos/core.h"
#include "ast/stmt/init_utils.h"
#include "diagnostics/init_utils.h"

Stmt *parse_se(ParseState *p) {
    parse_advance_tok(p); // consome 'se'
    ExprData cond_data;
    Expr *cond = parse_expr(p, &cond_data);
    if(cond == NULL)
        // Se ocorre um erro na condição, não saímos imediatamente. Em vez
        // disso, tentamos uma possível recuperação primeiro
        parse_sync(p, BLOCO_LOCAL);
    else if(!tipo_contains_s(TIPO_logico, cond_data.tipo))
        // Espera-se que a condição seja do tipo lógico
        diag_unexpected_type_sim(p->diagnostics, cond_data.loc,
                cond_data.tipo, TIPO_logico);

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
