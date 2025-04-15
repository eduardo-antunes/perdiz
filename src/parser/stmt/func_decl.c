#include "loc.h"
#include "valor.h"
#include "tipos.h"
#include "parser.h"
#include "tokens.h"

#include "sym/env.h"
#include "sym/core.h"
#include "sym/params.h"

#include "ast/stmt.h"
#include "string/view.h"

#include "diag/core.h"

void parse_const_err(ParseState *p, const char *suggestion) {
    diag_message_s(p->diagnostics, p->current_tok.loc, SEV_warning,
            "identificadores em maiúsculas são reservados para constantes",
            suggestion);
}

// Processa um único parâmetro e adiciona-o à lista
static void single_parameter(ParseState *p, Params *params) {
    switch(p->current_tok.tipo) {
        case TOK_ident:
            break;
        case TOK_const:
            parse_const_err(p, "Use pelo menos uma letra minúscula em nomes de parâmetro");
            break;
        default:
            if(!p->panic) diag_unexpected_tok(p->diagnostics,
                    p->current_tok, TOK_ident);
            p->panic = true;
            return;
    }
    StringView name = p->current_tok.as.texto;
    parse_advance_tok(p); // consome identificador

    Loc amper_loc = p->current_tok.loc;
    bool ref = parse_advance_if(p, TOK_ampersand);
    TipoAnota anota;
    Tipo tipo = parse_tipo(p, &anota);
    if(anota == ANOTA_ausente)
        diag_unexpected_tok_msg(p->diagnostics, p->current_tok,
                "uma anotação de tipo parcial ou completa");
    else if(ref && tipo_vetor(tipo))
        diag_message_s(p->diagnostics, amper_loc, SEV_hint,
                "operador '&' redundante",
                "Vetores são sempre passados por referência");
    params_push(params, name, tipo, ref);

    // Cada parâmetro é imediatamente declarado como uma variável no escopo da
    // função, para que seu uso dentro do corpo da mesma seja reconhecido
    env_push_var(&p->env, name, tipo);
}

// Processa uma lista de parâmetros até encontrar um ')', adicionando cada um
// à lista de parâmetros fornecida como argumento (desde que ela não seja nula)
static void parse_params(ParseState *p, Params *params) {
    bool first = true;
    while(p->current_tok.tipo != TOK_close_paren
            && p->current_tok.tipo != TOK_open_curly
            && p->current_tok.tipo != TOK_end) {
        if(!first) {
            if(p->current_tok.tipo != TOK_comma) {
                if(!p->panic) diag_unexpected_tok(p->diagnostics,
                        p->current_tok, TOK_comma);
                p->panic = true;
                return;
            }
            parse_advance_tok(p); // consome ','
        } else first = false;
        single_parameter(p, params);
    }
}

Stmt *parse_func_decl(ParseState *p) {
    parse_advance_tok(p); // consome 'função'
    switch(p->current_tok.tipo) {
        case TOK_ident:
            break;
        case TOK_const:
            parse_const_err(p, "Use pelo menos uma letra minúscula em nomes de função");
            break;
        default:
            if(!p->panic) diag_unexpected_tok(p->diagnostics,
                    p->current_tok, TOK_ident);
            p->panic = true;
            return NULL;
    }
    bool redeclared = false;
    StringView name = p->current_tok.as.texto;
    SymbolId sym = env_resolve(&p->env, name);
    if(sym != NO_SYMBOL) {
        diag_redeclaration(p->diagnostics, p->current_tok.loc,
                name, SYM_func);
        redeclared = true;
    }
    parse_advance_tok(p); // consome identificador
    if(!redeclared) sym = env_push_func(&p->env, name);

    Loc open_paren = p->current_tok.loc;
    parse_advance_expect(p, TOK_open_paren);

    // Processamento da lista de parâmetros. Os parâmetros existem no mesmo
    // escopo que o próprio corpo da função; portanto, esse escopo deve ser
    // inicializado antes desse processsamento
    Params *params = env_get_func_params(&p->env, sym);
    env_enter_new_scope(&p->env);
    parse_params(p, params);
    if(!parse_advance_if(p, TOK_close_paren))
        diag_message(p->diagnostics, open_paren, SEV_error,
                "parêntese aberto não foi fechado");

    // Processamos o tipo de retorno aqui
    TipoAnota anota_retorno;
    Tipo retorno = parse_tipo(p, &anota_retorno);
    if(anota_retorno != ANOTA_ausente)
        env_set_tipo(&p->env, sym, retorno);

    // Finalmente, processamos o corpo da função
    p->func = sym; // permite validar o tipo do retorno
    Stmt *body = parse_block_noscope(p);
    env_exit_current_scope(&p->env);
    p->func = NO_SYMBOL;
    return stmt_func_decl_new(&p->ast, sym, body);
}

static bool is_expr_beggining(TipoToken tok) {
    switch(tok) {
        case TOK_inteiro:
        case TOK_real:
        case TOK_logico:
        case TOK_texto:
        case TOK_carac:
        case TOK_ident:
        case TOK_const:
            return true;
        default:
            return false;
    }
}

Stmt *parse_retorne(ParseState *p) {
    Loc ret_loc = p->current_tok.loc;
    parse_advance_tok(p); // consome 'retorne'
    Tipo esperado = env_get_tipo(&p->env, p->func);

    if(is_expr_beggining(p->current_tok.tipo)) {
        ExprData ret_dat;
        Expr *ret = parse_expr(p, &ret_dat);

        // O tipo da expressão sendo retornada está correto?
        if(!tipo_contains(esperado, ret_dat.tipo)) {
            StringView name = env_get_name(&p->env, p->func);
            diag_wrong_return(p->diagnostics, ret_dat.loc,
                    name, ret_dat.tipo, esperado);
        }
        return stmt_retorne_new(&p->ast, ret);
    }
    // Expressão foi omitida. A função tem retorno vazio?
    if(!tipo_contains_s(TIPO_vazio, esperado)) {
        StringView name = env_get_name(&p->env, p->func);
        diag_wrong_return(p->diagnostics, ret_loc,
                name, tipo_simples_new(TIPO_vazio), esperado);
    }

    return stmt_retorne_new(&p->ast, NULL);
}
