#include "tokens.h"
#include "parser.h"
#include "scanner.h"

#include "sym/env.h"
#include "ast/core.h"
#include "diag/core.h"

static Stmt *global_stmt(ParseState *p) {
    Stmt *stmt;
    switch(p->current_tok.tipo) {
        case TOK_seja      : stmt = parse_seja(p, false); break;
        case TOK_funcao    : stmt = parse_func_decl(p);   break;
        case TOK_estrutura : stmt = parse_estrutura(p);   break;
        case TOK_open_curly:
            // Um bloco solto no código é um erro, mas, em termos sintáticos,
            // pode perfeitamente ser analisado
            diag_unexpected_tok_msg(p->diagnostics, p->current_tok,
                    "uma declaração qualquer");
            stmt = parse_block(p);
            break;
        default:
            if(!p->panic) diag_unexpected_tok_msg(p->diagnostics,
                    p->current_tok, "uma declaração qualquer");
            p->panic = true;
            return NULL;
    }
    while(p->current_tok.tipo == TOK_semi) parse_advance_tok(p);
    return stmt;
}

static void global_sync(ParseState *p) {
    while(p->panic) {
        switch(p->current_tok.tipo) {
            case TOK_estrutura:
            case TOK_open_curly:
            case TOK_funcao:
            case TOK_end:
                p->panic = false;
                break;
            default:
                parse_advance_tok(p);
        }
    }
}

ParseResult parse_prog(ParseState *p, const char *source_code) {
    scan_set_source(&p->scan, source_code);
    parse_advance_tok(p); // inicializa cache de token next
    parse_advance_tok(p); // inicializa cache de token current
    GenericVec *statements = ast_vec_new(&p->ast);
    while(p->current_tok.tipo != TOK_end) {
        Stmt *s = global_stmt(p);
        if(s == NULL) {
            global_sync(p);
            continue;
        }
        generic_vec_push(statements, s);
        global_sync(p);
    }
    p->ast.program = stmt_block_new(&p->ast, statements);
    scan_init(&p->scan, p->strings, p->diagnostics); // "limpa" scanner

    ParseResult res = {
        .tipos = p->tipos,
        .symbols = env_move_symbols(&p->env),
        .ast = p->ast,
    };
    // Essas chamadas de inicialização são essenciais para "limpar" o estado do
    // parser, garantindo que ele não guarde nenhuma referência às estruturas que
    // são aqui retornadas. Isso previne que elas sejam desalocadas pelo parser ao
    // chamar parser_free, de modo que possam continuar a ser utilizadas externamente
    tipo_arena_init(&p->tipos);
    ast_init(&p->ast);
    return res;
}
