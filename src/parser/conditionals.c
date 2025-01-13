#include <assert.h>

#include "parser.h"
#include "tokens.h"

#include "tipos/core.h"
#include "symbols/core.h"

#include "ast/expr/core.h"
#include "ast/stmt/init_utils.h"

#include "diagnostics/core.h"
#include "diagnostics/init_utils.h"

#include "utils/vec.h"
#include "utils/vec_arena.h"

Stmt *parse_se(ParseState *p) {
    parse_advance_tok(p); // consome 'se'
    ExprData cond_data;
    Expr *cond = parse_expr(p, &cond_data);
    if(cond == NULL)
        // Se ocorre um erro na condição, não saímos imediatamente. Em vez
        // disso, tentamos uma possível recuperação primeiro
        parse_sync_local(p);
    else if(!tipo_contains_s(TIPO_logico, cond_data.tipo))
        // Espera-se que a condição, caso esteja bem-formada sintaticamente,
        // seja do tipo lógico
        diag_unexpected_type_sim(p->diagnostics, cond_data.loc,
                cond_data.tipo, TIPO_logico);

    Stmt *then_do = parse_block(p, BLOCO_local), *else_do = NULL;
    if(p->current_tok.tipo == TOK_senao) {
        parse_advance_tok(p); // consome 'senão'
        if(p->current_tok.tipo == TOK_se)
            // senão-se: o corpo do senão é um se independente
            else_do = parse_se(p);
        else else_do = parse_block(p, BLOCO_local);
    }
    return stmt_se_new(&p->stmts, cond, then_do, else_do);
}

// Processa um caso individual
static Stmt *parse_caso(ParseState *p, Tipo controle_t) {
    // Um erro irrecuperável aqui é não começar com uma palavra-chave adequada
    if(p->current_tok.tipo != TOK_caso
            && p->current_tok.tipo != TOK_padrao) {
        static TipoToken kw[] = { TOK_caso, TOK_padrao };
        if(!p->panic) diag_unexpected_tok_var(p->diagnostics, p->current_tok,
                kw, 2);
        p->panic = true;
        return NULL;
    }
    bool padrao = (p->current_tok.tipo == TOK_padrao);
    parse_advance_tok(p); // consome 'caso' ou 'padrão'

    // Espera-se que a expressão que se segue a um 'caso' seja constante e que
    // tenha um tipo igual ao da variável de controle
    Expr *condition = NULL;
    if(!padrao) {
        ExprData expr_data;
        condition = parse_expr(p, &expr_data);
        if(!tipo_contains(controle_t, expr_data.tipo))
            diag_unexpected_type(p->diagnostics, expr_data.loc, expr_data.tipo,
                    controle_t);
        if(!expr_data.is_const)
            diag_message(p->diagnostics, expr_data.loc, SEV_error,
                    "esperava uma expressão constante");
    }

    Stmt *then_do = NULL;
    if(p->current_tok.tipo == TOK_open_curly)
        then_do = parse_block(p, BLOCO_local);
    return stmt_caso_new(&p->stmts, condition, then_do);
}

// Processa uma lista de casos
static GenericVec *bloco_casos(ParseState *p, Tipo controle_t) {
    Loc open_curly;
    bool got_open_curly = false;
    if(p->current_tok.tipo != TOK_open_curly) {
        if(!p->panic) diag_unexpected_tok(p->diagnostics, p->current_tok,
                TOK_open_curly);
        p->panic = true;
    } else {
        got_open_curly = true;
        open_curly = p->current_tok.loc;
        parse_advance_tok(p); // consome '{'
    }
    GenericVec *casos = vec_arena_new(&p->vecs);
    while(p->current_tok.tipo != TOK_end
            && p->current_tok.tipo != TOK_close_curly) {
        Stmt *caso = parse_caso(p, controle_t);
        if(caso == NULL) {
            // Passamos para o próximo
            parse_sync_escolha(p);
            continue;
        }
        // Adicionamos o caso à lista
        generic_vec_push(casos, caso);
        parse_sync_escolha(p);
    }
    if(p->current_tok.tipo != TOK_close_curly) {
        if(!p->panic && got_open_curly) diag_message(p->diagnostics, open_curly,
                SEV_error, "chave aberta não foi fechada");
        p->panic = true;
    } else parse_advance_tok(p); // consome '}'
    return casos;
}

/*
Stmt *parse_escolha(ParseState *p) {
    parse_advance_tok(p); // consome 'escolha'
    ExprData expr_data;
    Expr *expr = parse_sym(p, &expr_data);

    SymbolId controle;
    Tipo controle_t;
    if(expr == NULL) {
        // Tentamos uma possível recuperação caso a expressão de
        // controle não seja dada de maneira apropriada. Também assumimos
        // valores padrão para seu tipo e símbolo
        controle = NO_SYMBOL;
        controle_t = TIPO_INVAL;
        parse_sync_escolha(p);
    } else {
        // Assumimos, corretamente, que a expressão processada é simbólica e
        // conseguimos seus dados a partir daí
        assert(expr->tipo == EXPR_sym);
        controle = expr->as.sym;
        controle_t = expr_data.tipo;
    }
    GenericVec *casos = bloco_casos(p, controle_t);
    return stmt_escolha_new(&p->stmts, controle, casos);
}
*/
