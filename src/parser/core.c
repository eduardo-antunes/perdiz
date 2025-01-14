#include "parser.h"
#include "scanner.h"

#include "symbols/env.h"

#include "utils/vec_arena.h"
#include "ast/expr/arena.h"
#include "ast/lval/arena.h"
#include "ast/stmt/arena.h"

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
    p->panic = false;
    p->loop_depth = 0;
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

Stmt *parse_prog(ParseState *p) {
    parse_advance_tok(p); // inicializa cache de token
    return parse_block_global(p);
}

void parse_advance_tok(ParseState *p) {
    do p->current_tok = scan_get_token(&p->scan);
    while(p->current_tok.tipo == TOK_erro);
}
