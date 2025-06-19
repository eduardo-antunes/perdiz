#include "ast.h"
#include "string/view.h"
#include "sym.h"
#include "diag.h"
#include "tipos.h"
#include "parser.h"
#include "scanner.h"

#include "sym/env.h"
#include "def/tokens.h"

void parse_init(ParseState *p, StringRepo *str,
        DiagVec *diags, const char *source_code) {
    p->strings = str;
    p->diags = diags;
    p->func = NO_SYMBOL;
    p->loop_depth = 0;
    p->panic = false;

    tipo_arena_init(&p->tipos);
    env_init(&p->env);
    ast_init(&p->ast);
    scan_init(&p->scan, str, diags, source_code);
    p->current_tok.tipo = TOK_end;
}

void parse_free(ParseState *p) {
    tipo_arena_free(&p->tipos);
    env_free(&p->env);
    ast_free(&p->ast);
}

// -----------------------------------------------------------------------------

void parse_advance_tok(ParseState *p) {
    do p->current_tok = scan_token(&p->scan);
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
        if(!p->panic) diag_unexpected_tok(p->diags, p->current_tok, tok);
        p->panic = true;
        return false;
    }
    return true;
}

StringView parse_id(ParseState *p, bool *is_const) {
    return parse_id_with(p, is_const, "um identificador");
}

StringView parse_id_with(ParseState *p, bool *is_const, const char *err_msg) {
    if(p->current_tok.tipo != TOK_ident
            && p->current_tok.tipo != TOK_const) {
        if(!p->panic) diag_unexpected_tok_msg(p->diags,
                p->current_tok, err_msg);
        p->panic = true;
        return sv_init(NULL, 0);
    }
    if(is_const != NULL)
        *is_const = (p->current_tok.tipo == TOK_const);
    StringView name = p->scan.val.texto;
    parse_advance_tok(p); // consome identificador
    return name;
}
