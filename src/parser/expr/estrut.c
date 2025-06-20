#include "ast.h"
#include "diag.h"
#include "parser.h"

#include "ast/expr.h"
#include "def/tokens.h"
#include "def/expr_data.h"

#include "sym.h"
#include "sym/env.h"

#include "tipos.h"
#include "tipos/fields.h"

#include "def/loc.h"
#include "string/view.h"
#include "utils/ptr_vec.h"

typedef struct {
    Tipo t;
    Loc *loc;
    PtrVec *vec;
    Fields *fs;
} EstrutInitUserdata;

static void *estrut_init(ParseState *p, void *data_) {
    EstrutInitUserdata *data = data_;

    Loc name_loc = p->current_tok.loc;
    StringView name = parse_id(p, NULL);
    if(name.text == NULL) return NULL;
    loc_extend(data->loc, name_loc);

    if(!parse_advance_expect(p, TOK_colon)) return NULL;
    ExprData expr_dat;
    Expr *expr = parse_expr(p, &expr_dat);
    loc_extend(data->loc, expr_dat.loc);

    // Validamos tudo aquilo que acabamos de consumir somente se temos acesso
    // à uma lista válida dos campos esperados da estrutura
    if(data->fs == NULL) return data; // retorno não nulo, pois não é um erro
    Field f = fields_resolve(data->fs, name);
    Tipo field_tipo = fields_get_tipo(data->fs, f);
    if(f == NO_FIELD)
        diag_no_such_field(p->diags, name_loc,
                tipo_estrutura_name(data->t), name);
    else if(!tipo_contains(field_tipo, expr_dat.tipo))
        diag_unexpected_type(p->diags, expr_dat, field_tipo);
    else ptr_vec_set(data->vec, f, expr);
    return data;
}

static void *estrut_init_list(ParseState *p, void *data_) {
    EstrutInitUserdata *data = data_;
    data->vec = ast_vec_new(&p->ast);
    if(data->fs != NULL)
        ptr_vec_resize(data->vec, data->fs->count);

    parse_list(p, TOK_comma, TOK_close_curly,
            estrut_init, data, data->loc);
    return data->vec;
}

Expr *parse_estrut(ParseState *p, ExprData *data, StringView name) {
    Tipo t = TIPO_INVAL;
    Symbol sym = env_resolve(&p->env, name);
    if(sym == NO_SYMBOL || env_get_categoria(&p->env, sym) != SYM_tipo)
        diag_message(p->diags, data->loc, SEV_error,
                "não é o nome de uma estrutura");
    else t = env_get_tipo(&p->env, sym);

    EstrutInitUserdata u = {
        .t = t,
        .loc = &data->loc,
        .vec = NULL,
        .fs = tipo_estrutura_fields(t),
    };
    PtrVec *inits = parse_delims(p,
            TOK_open_curly, TOK_close_curly,
            estrut_init_list, &u, &data->loc,
            "chave aberta não foi fechada");
    data->tipo = t;
    data->is_const = false;
    return expr_estrut_new(&p->ast, inits);
}
