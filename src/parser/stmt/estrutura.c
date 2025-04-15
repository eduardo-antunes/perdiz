#include "tipos.h"
#include "tokens.h"
#include "parser.h"

#include "fields.h"
#include "diag/core.h"

#include "string/vec.h"
#include "string/view.h"

#include "ast/stmt.h"
#include "sym/core.h"

// Processa um nome só
StringView get_name(ParseState *p, bool *ok) {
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
            if(ok != NULL) *ok = false;
            return sv_init(NULL, 0);
    }
    StringView name = p->current_tok.as.texto;
    parse_advance_tok(p); // consome identificador
    return name;
}

// Processa uma declaração de campo
void field_decl(ParseState *p, Fields *fs) {
    bool ok = true, many = false;
    StringView name = get_name(p, &ok);
    if(!ok) return; // erro

    // Podem haver múltiplos nomes com o mesmo tipo em uma declaração
    StringVec names;
    string_vec_init(&names);
    if(parse_advance_if(p, TOK_comma)) {
        many = true;
        do {
            StringView name = get_name(p, &ok);
            if(!ok) return; // erro
            string_vec_push(&names, name);
        } while(parse_advance_if(p, TOK_comma));
    }

    TipoAnota anota;
    Tipo tipo = parse_tipo(p, &anota);
    if(anota != ANOTA_completa)
        diag_unexpected_tok_msg(p->diagnostics, p->current_tok,
                "uma anotação de tipo completa");
    fields_push(fs, name, tipo);
    if(!many) return; // não há mais campos
    for(size_t i = 0; i < names.count; ++i)
        fields_push(fs, names.contents[i], tipo);
    string_vec_free(&names);
}

// Processa os campos da estrutura
void parse_fields(ParseState *p, Fields *fs) {
    while(p->current_tok.tipo != TOK_close_curly
            && p->current_tok.tipo != TOK_end) {
        field_decl(p, fs);
        if(p->panic) return; // erro
        // Vírgula opcional após cada declaração de campo
        parse_advance_if(p, TOK_comma);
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
