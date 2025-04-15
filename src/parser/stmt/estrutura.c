#include "tipos.h"
#include "tokens.h"
#include "parser.h"

#include "fields.h"
#include "diag/core.h"
#include "string/view.h"

#include "ast/stmt.h"
#include "sym/core.h"

// Processa um único campo
void parse_single_field(ParseState *p, Fields *fs) {
    switch(p->current_tok.tipo) {
        case TOK_ident:
            break;
        case TOK_const:
            diag_should_not_be_const(p->diagnostics,
                    p->current_tok.loc, "campo de estrutura");
            break;
        default:
            if(!p->panic) diag_unexpected_tok(p->diagnostics,
                    p->current_tok, TOK_ident);
            p->panic = true;
            return;
    }
    StringView name = p->current_tok.as.texto;
    parse_advance_tok(p); // consome identificador

    TipoAnota anota;
    Tipo tipo = parse_tipo(p, &anota);
    if(anota != ANOTA_completa)
        diag_unexpected_tok_msg(p->diagnostics, p->current_tok,
                "uma anotação de tipo completa");
    fields_push(fs, name, tipo);
}

// Processa os campos da estrutura
void parse_fields(ParseState *p, Fields *fs) {
    bool first = true;
    while(p->current_tok.tipo != TOK_close_curly
            && p->current_tok.tipo != TOK_end) {
        // Todo campo após o primeiro deve ser precedido por vírgula
        if(!first && !parse_advance_if(p, TOK_comma)) {
            if(!p->panic) diag_unexpected_tok(p->diagnostics,
                    p->current_tok, TOK_comma);
            p->panic = true;
            return;
        } else first = false;
        // Aceita uma vírgula sobressalente ao final
        if(p->current_tok.tipo == TOK_close_curly) break;
        parse_single_field(p, fs);
    }
}

Stmt *parse_estrutura(ParseState *p) {
    parse_advance_tok(p); // consome 'estrutura'
    switch(p->current_tok.tipo) {
        case TOK_ident:
            break;
        case TOK_const:
            diag_should_not_be_const(p->diagnostics,
                    p->current_tok.loc, "estrutura");
            break;
        default:
            if(!p->panic) diag_unexpected_tok(p->diagnostics,
                    p->current_tok, TOK_ident);
            p->panic = true;
            return NULL;
    }
    StringView name = p->current_tok.as.texto;
    parse_advance_tok(p); // consome identificador
    Tipo tipo = tipo_estrutura_new(&p->tipos, name);

    if(p->current_tok.tipo != TOK_open_curly) {
        if(!p->panic) diag_unexpected_tok(p->diagnostics,
p->current_tok, TOK_open_curly);
        p->panic = true;
        return NULL;
    }
    Loc open_curly = p->current_tok.loc;
    parse_advance_tok(p); // consome '{'
    parse_fields(p, tipo_estrutura_fields(tipo));
    if(!p->panic && !parse_advance_if(p, TOK_close_curly)) {
        diag_message(p->diagnostics, open_curly, SEV_error,
                "chave aberta não foi fechada");
        p->panic = true;
    }

    SymbolId sym = env_push_tipo(&p->env, name, tipo);
    return stmt_estrutura_new(&p->ast, sym);
}
