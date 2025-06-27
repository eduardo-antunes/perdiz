#include "sym.h"
#include "tipos.h"
#include "diag.h"
#include "parser.h"

#include "sym/env.h"
#include "sym/params.h"

#include "def/attr.h"
#include "def/loc.h"
#include "def/tokens.h"

#include "string/vec.h"
#include "string/view.h"

// Obtém um nome de parâmetro
StringView get_param_name(ParseState *p) {
    bool is_const = false;
    Loc name_loc = p->current_tok.loc;
    StringView name = parse_id(p, &is_const);
    if(is_const) diag_should_not_be_const(p->diags,
            name_loc, "parâmetro");
    return name;
}

// Processa uma anotação de tipo com possibilidade de referência
static Tipo get_param_tipo(ParseState *p, Loc *loc, bool *is_ref) {
    if(!parse_advance_expect(p, TOK_colon)) return TIPO_INVAL;
    *is_ref = parse_advance_if(p, TOK_ampersand);
    return parse_apenas_tipo(p, loc);
}

// Adiciona um novo parâmetro, na lista e no ambiente
static void add_param(ParseState *p, Params *params, StringView name,
        Loc name_loc, Tipo t, bool is_ref) {
    Symbol sym = env_resolve_current(&p->env, name);
    if(sym != NO_SYMBOL) {
        diag_redeclaration(p->diags, name_loc, name,
                env_get_categoria(&p->env, sym));
        return; // apenas a primeira declaração é considerada
    }
    if(params != NULL) params_push(params, name, t, is_ref);
    if(!is_ref) env_push_var(&p->env, name, t);
    else env_push_ref(&p->env, name, t);
}

// -----------------------------------------------------------------------------

// Processa uma declaração de parâmetro individual
void *param_decl(ParseState *p, void *data_) {
    Params *params = data_;

    bool many = false;
    Loc name_loc = p->current_tok.loc;
    StringView name = get_param_name(p);
    if(name.text == NULL) return NULL; // erro

    // Pode ser que hajam múltiplos parâmetros de mesmo tipo aqui
    StringVec names;
    LocVec name_locs;
    loc_vec_init(&name_locs);
    string_vec_init(&names);

    if(parse_advance_if(p, TOK_comma)) {
        many = true;
        do {
            Loc name_loc = p->current_tok.loc;
            StringView name = get_param_name(p);
            if(name.text == NULL) return NULL; // erro
            string_vec_push(&names, name);
            loc_vec_push(&name_locs, name_loc);
        } while(parse_advance_if(p, TOK_comma));
    }

    bool ref;
    Loc tipo_loc;
    Tipo t = get_param_tipo(p, &tipo_loc, &ref);
    if(tipo_inval(t))
        diag_unexpected_tok_msg(p->diags, p->current_tok,
                "uma anotação de tipo parcial ou completa");
    if(ref && tipo_vetor(t)) {
        diag_message_s(p->diags, tipo_loc, SEV_hint,
                "operador '&' redundante",
                "Vetores são sempre passados por referência");
        ref = false; // vetores vão para a tabela como não referência
    }
    add_param(p, params, name, name_loc, t, ref);
    if(!many) return p; // sem mais nomes

    for(int i = 0; i < names.count; ++i)
        add_param(p, params, names.contents[i],
                name_locs.contents[i], t, ref);
    loc_vec_free(&name_locs);
    string_vec_free(&names);
    return p;
}

// Processa os parâmetros de uma função
void *parse_params(ParseState *p, void *data_) {
    parse_list(p, TOK_comma, TOK_close_paren,
            param_decl, data_, NULL);
    return NULL; // não importa
}

// -----------------------------------------------------------------------------

Stmt *parse_func_decl(ParseState *p, StmtData *data) {
    data->returns = false;
    parse_advance_tok(p); // consome 'função'
    bool is_const = false;
    Loc name_loc = p->current_tok.loc;
    StringView name = parse_id(p, &is_const);
    if(name.text == NULL) return NULL;
    if(is_const) diag_should_not_be_const(p->diags,
            name_loc, "função");

    Symbol sym = env_resolve(&p->env, name);
    if(sym != NO_SYMBOL) {
        diag_redeclaration(p->diags, name_loc, name,
                env_get_categoria(&p->env, sym));
        sym = NO_SYMBOL; // evita alterar a função que já existe
    } else sym = env_push_func(&p->env, name);


    // Processamento da lista de parâmetros
    env_enter_new_scope(&p->env);
    Params *params = env_get_func_params(&p->env, sym);
    parse_delims(p,
            TOK_open_paren, TOK_close_paren,
            parse_params, params, NULL,
            "parêntese aberto não foi fechado");

    // Processamento do tipo de retorno
    Loc retorno_loc;
    Tipo retorno = parse_opt_tipo(p, &retorno_loc);
    env_set_tipo(&p->env, sym, retorno);

    // Finalmente, processamos o corpo da função. Verificamos aqui se ela tem
    // ou não retorno, utilizando o atributo sintetizado returns
    p->func = sym; // permite validar o tipo do retorno
    StmtData body_dat;
    Stmt *body = parse_block_noscope(p, &body_dat);
    if(!body_dat.returns && !tipo_contains_s(TIPO_vazio, retorno))
        diag_missing_return(p->diags, name_loc, name);

    env_exit_current_scope(&p->env);
    p->func = NO_SYMBOL;
    return stmt_func_decl_new(&p->ast, sym, body);
}

// -----------------------------------------------------------------------------

Stmt *parse_retorne(ParseState *p, StmtData *data) {
    data->returns = true;
    Loc ret_loc = p->current_tok.loc;
    parse_advance_tok(p); // consome 'retorne'
    Tipo esperado = env_get_tipo(&p->env, p->func);

    ExprData ret_dat;
    Expr *ret = parse_optexpr(p, &ret_dat);
    if(ret != NULL) {
        // O tipo da expressão sendo retornada está correto?
        if(!tipo_contains(esperado, ret_dat.tipo)) {
            StringView name = env_get_name(&p->env, p->func);
            diag_wrong_return(p->diags, ret_dat.loc,
                    name, ret_dat.tipo, esperado);
        }
        return stmt_retorne_new(&p->ast, ret);
    }
    // Expressão foi omitida. A função tem retorno vazio?
    if(!tipo_contains_s(TIPO_vazio, esperado)) {
        StringView name = env_get_name(&p->env, p->func);
        diag_wrong_return(p->diags, ret_loc,
                name, tipo_simples_new(TIPO_vazio), esperado);
    }

    return stmt_retorne_new(&p->ast, NULL);
}
