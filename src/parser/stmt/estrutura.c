#include "sym.h"
#include "diag.h"
#include "tipos.h"
#include "parser.h"

#include "ast/stmt.h"
#include "def/tokens.h"
#include "tipos/fields.h"

#include "string/vec.h"
#include "string/view.h"

StringView get_field_name(ParseState *p) {
    bool is_const = false;
    Loc name_loc = p->current_tok.loc;
    StringView name = parse_ident(p, &is_const);
    if(is_const) diag_should_not_be_const(p->diagnostics,
            name_loc, "campo de estrutura");
    return name;
}

// Processa uma declaração de campo
void field_decl(ParseState *p, Fields *fs) {
    bool many = false;
    StringView name = get_field_name(p);
    if(name.text == NULL) return; // erro

    // Podem haver múltiplos nomes com o mesmo tipo em uma declaração
    StringVec names;
    string_vec_init(&names);
    if(parse_advance_if(p, TOK_comma)) {
        many = true;
        do {
            StringView name = get_field_name(p);
            if(name.text == NULL) return; // erro
            string_vec_push(&names, name);
        } while(parse_advance_if(p, TOK_comma));
    }

    TipoData tipo_dat;
    Tipo tipo = parse_tipo(p, &tipo_dat);
    if(tipo_dat.anota != ANOTA_completa)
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
    bool is_const = false;
    Loc name_loc = p->current_tok.loc;
    StringView name = parse_ident(p, &is_const);
    if(name.text == NULL) return NULL;
    if(is_const) diag_should_not_be_const(p->diagnostics,
            name_loc, "estrutura");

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

    Symbol sym = env_push_tipo(&p->env, name, tipo);
    return stmt_estrutura_new(&p->ast, sym);
}
