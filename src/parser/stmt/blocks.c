#include "parser.h"
#include "symbols/env.h"
#include "tokens.h"

#include "utils/vec.h"
#include "utils/vec_arena.h"
#include "ast/stmt/init_utils.h"

#include "diagnostics/core.h"
#include "diagnostics/init_utils.h"

static Stmt *local_stmt(ParseState *p) {
    switch(p->current_tok.tipo) {
        case TOK_seja       : return parse_seja(p);
        case TOK_ident      : return parse_atrib_or_funcall(p);
        case TOK_const      : return parse_atrib_or_funcall(p);
        case TOK_se         : return parse_se_senao(p);
        case TOK_escolha    : return parse_escolha(p);
        case TOK_enquanto   : return parse_enquanto(p);
        case TOK_para       : return parse_para(p);
        case TOK_open_curly : return parse_block(p);
        case TOK_chega      : return parse_chega(p);
        case TOK_proximo    : return parse_proximo(p);
        default:
            if(!p->panic) diag_unexpected_tok_msg(p->diagnostics,
                    p->current_tok, "uma instrução qualquer");
            p->panic = true;
            return NULL;
    }
}

static void local_sync(ParseState *p) {
    while(p->panic) {
        switch(p->current_tok.tipo) {
            case TOK_open_curly:
            case TOK_seja:
            case TOK_se:
            case TOK_escolha:
            case TOK_enquanto:
            case TOK_para:
            case TOK_end:
            case TOK_close_curly:
                p->panic = false;
                break;
            default:
                parse_advance_tok(p);
        }
    }
}

Stmt *parse_block_noscope(ParseState *p) {
    Loc open_curly;
    bool had_open_curly = false;
    local_sync(p); // saímos do modo de pânico
    if(p->current_tok.tipo == TOK_open_curly) {
        had_open_curly = true;
        open_curly = p->current_tok.loc;
        parse_advance_tok(p); // consome '{'
    } else {
        if(!p->panic) diag_unexpected_tok(p->diagnostics, p->current_tok,
                TOK_open_curly);
        p->panic = true;
    }
    // Processamos a lista de instruções até que o bloco feche
    GenericVec *statements = vec_arena_new(&p->vecs);
    while(p->current_tok.tipo != TOK_end
            && p->current_tok.tipo != TOK_close_curly) {
        Stmt *stmt = local_stmt(p);
        if(stmt == NULL) {
            local_sync(p);
            continue;
        }
        generic_vec_push(statements, stmt);
        local_sync(p);
    }
    if(p->current_tok.tipo != TOK_close_curly) {
        if(!p->panic) {
            if(had_open_curly) diag_message(p->diagnostics, open_curly,
                    SEV_error, "chave aberta não foi fechada");
            else diag_unexpected_tok(p->diagnostics, p->current_tok,
                    TOK_close_curly);
        }
        p->panic = true;
    } else parse_advance_tok(p); // consome '}'
    return stmt_block_new(&p->statements, statements);
}

Stmt *parse_block(ParseState *p) {
    env_enter_new_scope(&p->env);
    Stmt *block = parse_block_noscope(p);
    env_exit_current_scope(&p->env);
    return block;
}
