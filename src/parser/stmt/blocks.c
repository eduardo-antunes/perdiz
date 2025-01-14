#include "parser.h"
#include "symbols/env.h"
#include "tokens.h"

#include "utils/vec.h"
#include "utils/vec_arena.h"
#include "ast/stmt/init_utils.h"

#include "diagnostics/core.h"
#include "diagnostics/init_utils.h"

// Processamento de blocos globais e locais. Define quais tipos de instruções
// são reconhecidos em cada um. Todas as funções públicas aqui começam com o
// prefixo parse_block, para manter um padrão consistente

static Stmt *loop_statement(ParseState *p) {
    Stmt *res = NULL;
    bool chega = (p->current_tok.tipo == TOK_chega);
    const char *message = chega ?
        "instrução 'chega' só faz algo dentro de um laço"  :
        "instrução 'próximo' só faz algo dentro de um laço";
    if(p->loop_depth == 0)
        diag_message_s(p->diagnostics, p->current_tok.loc, SEV_warning,
                message, "Instrução será ignorada");
    else res = chega ? stmt_chega_new(&p->statements)
        : stmt_proximo_new(&p->statements);
    parse_advance_tok(p); // consome o token da instrução
    return res;
}

static Stmt *global_statement(ParseState *p) {
    switch(p->current_tok.tipo) {
        case TOK_seja       : return parse_seja(p);
        case TOK_ident      : return parse_ident_stmt(p);
        case TOK_const      : return parse_ident_stmt(p);
        case TOK_se         : return parse_se_senao(p);
        case TOK_escolha    : return parse_escolha(p);
        case TOK_enquanto   : return parse_enquanto(p);
        case TOK_open_curly : return parse_block_local(p);
        case TOK_chega      : return loop_statement(p);
        case TOK_proximo    : return loop_statement(p);
        default:
            if(!p->panic) diag_unexpected_tok_msg(p->diagnostics,
                    p->current_tok, "uma instrução qualquer");
            p->panic = true;
            return NULL;
    }
}

static Stmt *local_statement(ParseState *p) {
    return global_statement(p); // temporário
}

// -----------------------------------------------------------------------------

Stmt *parse_block_global(ParseState *p) {
    GenericVec *statements = vec_arena_new(&p->vecs);
    while(p->current_tok.tipo != TOK_end) {
        Stmt *stmt = global_statement(p);
        if(stmt == NULL) {
            parse_sync_global(p);
            continue;
        }
        generic_vec_push(statements, stmt);
        parse_sync_global(p);
    }
    return stmt_block_new(&p->statements, statements);
}

Stmt *parse_block_local(ParseState *p) {
    Loc open_curly;
    bool had_open_curly = false;
    parse_sync_local(p); // saímos do modo de pânico
    if(p->current_tok.tipo == TOK_open_curly) {
        had_open_curly = true;
        open_curly = p->current_tok.loc;
        parse_advance_tok(p); // consome '{'
    } else {
        if(!p->panic) diag_unexpected_tok(p->diagnostics, p->current_tok,
                TOK_open_curly);
        p->panic = true;
    }
    env_enter_new_scope(&p->env); // começamos novo escopo
    // Processamos a lista de instruções até que o bloco feche
    GenericVec *statements = vec_arena_new(&p->vecs);
    while(p->current_tok.tipo != TOK_end
            && p->current_tok.tipo != TOK_close_curly) {
        Stmt *stmt = local_statement(p);
        if(stmt == NULL) {
            parse_sync_local(p);
            continue;
        }
        generic_vec_push(statements, stmt);
        parse_sync_local(p);
    }
    env_exit_current_scope(&p->env); // saímos do novo escopo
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

Stmt *parse_block_loop(ParseState *p) {
    p->loop_depth += 1;
    Stmt *block = parse_block_local(p);
    p->loop_depth -= 1;
    return block;
}
