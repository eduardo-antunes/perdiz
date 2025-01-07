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
        case TOK_se   : return parse_se(p);
        case TOK_seja : return parse_seja(p);
        case TOK_ident: return parse_ident_stmt(p);
        case TOK_const: return parse_ident_stmt(p);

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
    if(bloco != BLOCO_GLOBAL) {
        if(p->current_tok.tipo != TOK_open_curly) {
            if(!p->panic) diag_unexpected_tok(p->diagnostics, p->current_tok,
                    TOK_open_curly);
            p->panic = true;
            parse_sync(p, bloco); // Tentativa de recuperação
        } else parse_advance_tok(p); // consome '{'
        // Indepentemente de ter a chave ou não, inicia novo escopo
        env_enter_new_scope(&p->env);
    }
    while(p->current_tok.tipo != TOK_end && (bloco == BLOCO_GLOBAL
                || p->current_tok.tipo != TOK_close_curly)) {
        // Processamos cada instrução individual aqui
        Stmt *stmt = single_stmt(p, bloco);
        if(stmt == NULL) {
            parse_sync(p, bloco);
            continue; // passamos para a próxima
        }
        // Adicionamos a nova instrução à lista
        generic_vec_push(statements, stmt);
    }
    // Caso o bloco não seja global, deve encerrar com '}' e fechar o escopo
    if(bloco != BLOCO_GLOBAL) {
        env_exit_current_scope(&p->env);
        if(p->current_tok.tipo != TOK_close_curly) {
            if(!p->panic) diag_unexpected_tok(p->diagnostics, p->current_tok,
                    TOK_close_curly);
            p->panic = true;
        } else parse_advance_tok(p); // consome '}'
    }
    return stmt_block_new(&p->stmts, statements);
}
