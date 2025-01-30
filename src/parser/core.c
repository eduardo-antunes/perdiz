#include "parser.h"
#include "scanner.h"

#include "symbols/env.h"
#include "diagnostics/init_utils.h"

#include "tokens.h"
#include "utils/vec.h"
#include "utils/vec_arena.h"

#include "ast/expr/arena.h"
#include "ast/lval/arena.h"

#include "ast/stmt/arena.h"
#include "ast/stmt/init_utils.h"

void parse_init(ParseState *p, StringRepo *strings,
        DiagnosticVec *diagnostics, const char *source_code) {
    p->strings = strings;
    p->diagnostics = diagnostics;

    // Inicializando alocadores de memória
    vec_arena_init(&p->vecs);
    expr_arena_init(&p->expressions);
    lval_arena_init(&p->lvalues);
    stmt_arena_init(&p->statements);
    tipo_arena_init(&p->tipos);

    // Inicializando contexto léxico e semântico
    scan_init(&p->scan, strings, diagnostics, source_code);
    p->current_tok.tipo = TOK_end; // cache não é feito de imediato
    env_init(&p->env);
    p->loop_depth = 0;
    p->panic = false;
}

SymTable parse_free(ParseState *p) {
    p->strings = NULL;
    p->diagnostics = NULL;

    // Desalocando alocadores de memória. Isso também desaloca toda a AST. Por
    // essa razão, é algo que mudará no futuro para permitir que ela sobreviva
    // e seja usada em fases posteriores
    vec_arena_free(&p->vecs);
    expr_arena_free(&p->expressions);
    lval_arena_free(&p->lvalues);
    stmt_arena_free(&p->statements);
    tipo_arena_free(&p->tipos);

    // Desalocando contexto léxico e semântico, retornando a tabela de símbolos
    p->current_tok.tipo = TOK_end;
    return env_free(&p->env);
}

// -----------------------------------------------------------------------------

void parse_advance_tok(ParseState *p) {
    do p->current_tok = scan_get_token(&p->scan);
    while(p->current_tok.tipo == TOK_erro);
}

bool parse_advance_if(ParseState *p, TipoToken tok) {
    if(p->current_tok.tipo == tok) {
        parse_advance_tok(p); // consome token
        return true;
    }
    return false;
}

bool parse_advance_expect(ParseState *p, TipoToken tok) {
    if(!parse_advance_if(p, tok)) {
        if(!p->panic) diag_unexpected_tok(p->diagnostics, p->current_tok, tok);
        p->panic = true;
        return false;
    }
    return true;
}

// -----------------------------------------------------------------------------

static Stmt *global_stmt(ParseState *p) {
    Stmt *stmt;
    switch(p->current_tok.tipo) {
        // Eventualmente haverão mais possibilidades de instrução aqui
        case TOK_open_curly : stmt = parse_block(p); break;
        default:
            if(!p->panic) diag_unexpected_tok_msg(p->diagnostics,
                    p->current_tok, "um bloco entre chaves");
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
