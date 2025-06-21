#include "ast.h"
#include "parser.h"

#include "sym/env.h"
#include "def/attr.h"
#include "def/tokens.h"
#include "def/prog_desc.h"

// Processa uma instrução do bloco global
static Stmt *global_stmt(ParseState *p) {
    Stmt *stmt;
    StmtData data; // não é usado
    switch(p->current_tok.tipo) {
        case TOK_seja      : stmt = parse_seja(p, true, &data);  break;
        case TOK_funcao    : stmt = parse_func_decl(p, &data);   break;
        case TOK_estrutura : stmt = parse_estrut_decl(p, &data); break;
        case TOK_open_curly:
            // Um bloco solto no código é um erro, mas pode ser analisado
            diag_unexpected_tok_msg(p->diags, p->current_tok,
                    "uma declaração qualquer");
            stmt = parse_block(p, &data);
            break;
        default:
            if(!p->panic) diag_unexpected_tok_msg(p->diags,
                    p->current_tok, "uma declaração qualquer");
            p->panic = true;
            return NULL;
    }
    while(p->current_tok.tipo == TOK_semi) parse_advance_tok(p);
    return stmt;
}

// Sincronização no bloco global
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

ProgramDesc parse_prog(ParseState *p) {
    parse_advance_tok(p); // inicializa cache de token atual
    PtrVec *statements = ast_vec_new(&p->ast);
    while(p->current_tok.tipo != TOK_end) {
        Stmt *s = global_stmt(p);
        if(s == NULL) {
            global_sync(p);
            continue;
        }
        ptr_vec_push(statements, s);
        global_sync(p);
    }
    p->ast.root = stmt_block_noscope_new(&p->ast, statements);

    ProgramDesc prog;
    program_desc_init(&prog, p->ast, env_move_symbols(&p->env), p->tipos);
    // Essas chamadas de inicialização são essenciais para "limpar" o estado do
    // parser, garantindo que ele não guarde nenhuma referência às estruturas que
    // são aqui retornadas. Isso previne que elas sejam desalocadas pelo parser ao
    // chamar parser_free, de modo que possam continuar a ser utilizadas externamente
    tipo_arena_init(&p->tipos);
    ast_init(&p->ast);
    return prog;
}
