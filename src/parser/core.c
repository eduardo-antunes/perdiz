#include "parser.h"
#include "scanner.h"

#include "symbols/env.h"
#include "diagnostics/init_utils.h"

#include "tokens.h"
#include "generic_vec.h"
#include "tipos/arena.h"

#include "ast/expr.h"
#include "ast/lval.h"
#include "ast/stmt.h"

void parse_init(ParseState *p, StringRepo *strings,
        DiagnosticVec *diagnostics, TipoArena *tipos,
        const char *source_code) {
    p->strings = strings;
    p->diagnostics = diagnostics;
    p->tipos = tipos;

    // Inicializando alocadores de memória
    vec_arena_init(&p->vecs);
    expr_arena_init(&p->expressions);
    lval_arena_init(&p->lvalues);
    stmt_arena_init(&p->statements);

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
    p->tipos = NULL;

    // Desalocando alocadores de memória. Isso também desaloca toda a AST. Por
    // essa razão, é algo que mudará no futuro para permitir que ela sobreviva
    // e seja usada em fases posteriores
    vec_arena_free(&p->vecs);
    expr_arena_free(&p->expressions);
    lval_arena_free(&p->lvalues);
    stmt_arena_free(&p->statements);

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
