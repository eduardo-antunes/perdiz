#include "parser.h"
#include "tokens.h"
#include "generic_vec.h"

#include "sym/env.h"
#include "ast/stmt.h"
#include "diag/core.h"

static Stmt *local_stmt(ParseState *p, bool *retorne) {
    if(*retorne)
        // Essa é uma lição aprendida da linguagem lua
        diag_message_s(p->diagnostics, p->current_tok.loc, SEV_error,
                "instruções após um retorno não são permitidas",
                "Mesmo que fossem, não teriam nenhum efeito");
    Stmt *stmt;
    switch(p->current_tok.tipo) {
        case TOK_seja       : stmt = parse_seja(p);          break;
        case TOK_ident      : stmt = parse_atrib_or_call(p); break;
        case TOK_const      : stmt = parse_atrib_or_call(p); break;
        case TOK_se         : stmt = parse_se_senao(p);      break;
        case TOK_escolha    : stmt = parse_escolha(p);       break;
        case TOK_enquanto   : stmt = parse_enquanto(p);      break;
        case TOK_para       : stmt = parse_para(p);          break;
        case TOK_open_curly : stmt = parse_block(p);         break;
        case TOK_chega      : stmt = parse_chega(p);         break;
        case TOK_proximo    : stmt = parse_proximo(p);       break;
        case TOK_retorne:
            *retorne = true;
            stmt = parse_retorne(p);
            break;
        default:
            if(!p->panic) diag_unexpected_tok_msg(p->diagnostics,
                    p->current_tok, "uma instrução qualquer");
            p->panic = true;
            return NULL;
    }
    while(p->current_tok.tipo == TOK_semi) parse_advance_tok(p);
    return stmt;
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
    bool had_open_curly = false, retorne = false;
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
    GenericVec *statements = ast_vec_new(&p->ast);
    while(p->current_tok.tipo != TOK_end
            && p->current_tok.tipo != TOK_close_curly) {
        Stmt *stmt = local_stmt(p, &retorne);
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
    return stmt_block_new(&p->ast, statements);
}

Stmt *parse_block(ParseState *p) {
    env_enter_new_scope(&p->env);
    Stmt *block = parse_block_noscope(p);
    env_exit_current_scope(&p->env);
    return block;
}
