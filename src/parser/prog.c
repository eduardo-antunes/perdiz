#include "parser.h"
#include "tokens.h"

#include "diagnostics/init_utils.h"

static Stmt *global_stmt(ParseState *p) {
    Stmt *stmt;
    switch(p->current_tok.tipo) {
        case TOK_funcao : stmt = parse_func_decl(p); break;
        case TOK_open_curly:
            // Um bloco solto no código é um erro, mas, em termos sintáticos,
            // pode perfeitamente ser analisado
            diag_unexpected_tok_msg(p->diagnostics, p->current_tok,
                    "uma declaração de função");
            stmt = parse_block(p);
            break;
        default:
            if(!p->panic) diag_unexpected_tok_msg(p->diagnostics,
                    p->current_tok, "uma declaração de função");
            p->panic = true;
            return NULL;
    }
    while(p->current_tok.tipo == TOK_semi) parse_advance_tok(p);
    return stmt;
}

static void global_sync(ParseState *p) {
    while(p->panic) {
        switch(p->current_tok.tipo) {
            case TOK_open_curly:
            case TOK_end:
                p->panic = false;
                break;
            default:
                parse_advance_tok(p);
        }
    }
}

Stmt *parse_prog(ParseState *p) {
    parse_advance_tok(p); // inicializa cache de token
    GenericVec *statements = vec_arena_new(&p->vecs);
    while(p->current_tok.tipo != TOK_end) {
        Stmt *s = global_stmt(p);
        if(s == NULL) {
            global_sync(p);
            continue;
        }
        generic_vec_push(statements, s);
        global_sync(p);
    }
    return stmt_block_new(&p->statements, statements);
}
