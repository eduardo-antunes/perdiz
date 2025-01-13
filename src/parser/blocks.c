#include "diagnostics/core.h"
#include "parser.h"
#include "tokens.h"

#include "utils/vec.h"
#include "utils/vec_arena.h"

#include "ast/stmt/init_utils.h"
#include "diagnostics/init_utils.h"

// Processa uma instrução qualquer, de acordo com o tipo de bloco em que se encontra
static Stmt *single_stmt(ParseState *p, TipoBloco bloco) {
    // Por enquanto, ignoramos o tipo de bloco. Mas isso vai ser relevante no
    // futuro, pois nem toda instrução é válida em todo lugar
    switch(p->current_tok.tipo) {
        case TOK_se     : return parse_se(p);
        /*case TOK_escolha: return parse_escolha(p);*/
        case TOK_seja   : return parse_seja(p);
        case TOK_ident  : return parse_ident_stmt(p);
        case TOK_const  : return parse_ident_stmt(p);
        case TOK_open_curly: return parse_block(p, BLOCO_local);

        default:
            if(!p->panic) diag_unexpected_tok_msg(p->diagnostics, p->current_tok,
                    "uma instrução qualquer");
            p->panic = true;
            return NULL;
    }
}

Stmt *parse_block(ParseState *p, TipoBloco bloco) {
    GenericVec *statements = vec_arena_new(&p->vecs);
    // Caso o bloco não seja global, deve começar com '{' e iniciar um novo
    // escopo para amarrações próprias
    Loc open_curly;
    bool got_open_curly = false;
    if(bloco != BLOCO_global) {
        if(p->current_tok.tipo != TOK_open_curly) {
            if(!p->panic) diag_unexpected_tok(p->diagnostics, p->current_tok,
                    TOK_open_curly);
            p->panic = true;
            parse_sync_b(p, bloco); // Tentativa de recuperação
        } else {
            got_open_curly = true;
            open_curly = p->current_tok.loc;
            parse_advance_tok(p); // consome '{'
        }
        // Indepentemente de ter a chave ou não, inicia novo escopo
        env_enter_new_scope(&p->env);
    }
    while(p->current_tok.tipo != TOK_end && (bloco == BLOCO_global
                || p->current_tok.tipo != TOK_close_curly)) {
        // Processamos cada instrução individual aqui
        Stmt *stmt = single_stmt(p, bloco);
        if(stmt == NULL) {
            // Passamos para a próxima
            parse_sync_b(p, bloco);
            continue;
        }
        // Adicionamos a nova instrução à lista
        generic_vec_push(statements, stmt);
        parse_sync_b(p, bloco);
    }
    // Caso o bloco não seja global, deve encerrar com '}' e fechar o escopo
    if(bloco != BLOCO_global) {
        env_exit_current_scope(&p->env);
        if(p->current_tok.tipo != TOK_close_curly) {
            if(!p->panic && got_open_curly) diag_message(p->diagnostics,
                    open_curly, SEV_error, "chave aberta não foi fechada");
            p->panic = true;
        } else parse_advance_tok(p); // consome '}'
    }
    return stmt_block_new(&p->stmts, statements);
}
