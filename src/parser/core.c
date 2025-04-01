#include "parser.h"
#include "scanner.h"

#include "sym/env.h"
#include "sym/core.h"
#include "diag/core.h"

#include "tokens.h"
#include "ast/core.h"
#include "tipos.h"

void parse_init(ParseState *p, StringRepo *str, DiagVec *diags) {
    p->strings = str;
    p->diagnostics = diags;
    p->func = NO_SYMBOL;

    tipo_arena_init(&p->tipos);
    env_init(&p->env);
    ast_init(&p->ast);

    scan_init(&p->scan, str, diags);
    p->current_tok.tipo = p->next_tok.tipo = TOK_end;
    p->loop_depth = 0;
    p->panic = false;
}

void parse_free(ParseState *p) {
    tipo_arena_free(&p->tipos);
    env_free(&p->env);
    ast_free(&p->ast);
    parse_init(p, p->strings, p->diagnostics);
}

void parse_result_free(ParseResult *res) {
    ast_free(&res->ast);
    st_free(&res->symbols);
    tipo_arena_free(&res->tipos);
}

// -----------------------------------------------------------------------------

void parse_advance_tok(ParseState *p) {
    do {
        p->current_tok = p->next_tok;
        p->next_tok = scan_get_token(&p->scan);
    } while(p->current_tok.tipo == TOK_erro);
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
