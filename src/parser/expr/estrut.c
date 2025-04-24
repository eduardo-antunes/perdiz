#include "ast/expr.h"
#include "diag/core.h"
#include "fields.h"
#include "loc.h"
#include "tipos.h"
#include "parser.h"
#include "tokens.h"

#include "sym/env.h"
#include "ast/core.h"
#include "string/view.h"
#include "generic_vec.h"

// Cria dados de expressão para um símbolo específico
static ExprData make_expr_data(const Env *env, SymbolId sym, Loc loc) {
    return (ExprData){
        .loc = loc, .tipo = env_get_tipo(env, sym),
        .is_const = env_get_categoria(env, sym) == SYM_const,
    };
}

// Processa os inicializadores de campos
static GenericVec *parse_field_exprs(ParseState *p, Tipo estrut,
        Loc *loc) {
    GenericVec *field_exprs = ast_vec_new(&p->ast);
    Fields *fs = tipo_estrutura_fields(estrut);
    if(fs != NULL) generic_vec_resize(field_exprs, fs->count);
    // Processamos uma série de pares na forma identificador ':' expressão,
    // onde todos após o primeiro devem ser precedidos por vírgula
    bool first = true;
    while(p->current_tok.tipo != TOK_close_square
            && p->current_tok.tipo != TOK_end) {
        if(!first) {
            if(!parse_advance_expect(p, TOK_comma))
                return NULL;
        } else first = false;
        // Vírgula sobressalente aceita
        if(p->current_tok.tipo == TOK_close_square
                || p->current_tok.tipo == TOK_end)
            break;

        if(p->current_tok.tipo != TOK_ident
                && p->current_tok.tipo != TOK_const) {
            if(!p->panic) diag_unexpected_tok_msg(p->diagnostics,
                    p->current_tok, "o nome de um campo");
            p->panic = true;
            return NULL;
        }
        Loc name_loc = p->current_tok.loc;
        StringView name = p->current_tok.as.texto;
        parse_advance_tok(p); // consome identificador
        loc_extend(loc, name_loc);

        if(!parse_advance_expect(p, TOK_colon)) return NULL;
        ExprData expr_dat;
        Expr *expr = parse_expr(p, &expr_dat);
        loc_extend(loc, expr_dat.loc);

        if(fs != NULL) {
            // Validamos o tipo da expressão de acordo com o campo e então a
            // inserimos na lista de valores inicializadores, caso o campo
            // exista
            FieldId f = fields_resolve(fs, name);
            Tipo field_tipo = fields_get_tipo(fs, f);
            if(f == NO_FIELD)
                diag_no_such_field(p->diagnostics, name_loc,
                        tipo_estrutura_name(estrut), name);
            else if(!tipo_contains(field_tipo, expr_dat.tipo))
                diag_unexpected_type(p->diagnostics, expr_dat, field_tipo);
            else generic_vec_set(field_exprs, f, expr);
        }
    }
    return field_exprs;
}

// Processa um literal de estrutura. Parte do pressuposto de que o colchete
// aberto e o nome do tipo já foram reconhecidos, mas não consumidos
Expr *parse_estrutura_expr(ParseState *p, ExprData *data) {
    Loc tipo_loc = p->current_tok.loc;
    data->loc = tipo_loc;
    StringView tipo_nome = p->current_tok.as.texto;
    parse_advance_tok(p); // consome identificador
    Loc open_square = p->current_tok.loc;
    loc_extend(&data->loc, open_square);
    parse_advance_tok(p); // consome '['

    Tipo tipo = TIPO_INVAL;
    SymbolId sym = env_resolve(&p->env, tipo_nome);
    if(sym == NO_SYMBOL)
        diag_undefined_ref(p->diagnostics, tipo_loc, tipo_nome, SYM_tipo);
    else if(env_get_categoria(&p->env, sym) != SYM_tipo)
        diag_unexpected_type_msg(p->diagnostics,
                make_expr_data(&p->env, sym, tipo_loc),
                "uma estrutura qualquer");
    else tipo = env_get_tipo(&p->env, sym);

    GenericVec *campos = parse_field_exprs(p, tipo, &data->loc);
    if(p->current_tok.tipo != TOK_close_square) {
        if(!p->panic) diag_message(p->diagnostics, open_square, SEV_error,
                "colchete aberto não foi fechado");
        p->panic = true;
        return NULL;
    }
    loc_extend(&data->loc, p->current_tok.loc);
    parse_advance_tok(p); // consome '['

    data->tipo = tipo;
    data->is_const = false; // jamais é considerado constante
    return expr_estrutura_new(&p->ast, campos);
}
