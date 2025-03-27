#include "ast/stmt.h"
#include "parser.h"
#include "tipos.h"
#include "tokens.h"
#include "strings/view.h"

#include "symbols/env.h"
#include "symbols/core.h"
#include "symbols/params.h"

#include "diagnostics/core.h"
#include "diagnostics/init_utils.h"
#include "utils.h"
#include "valor.h"

// Acusa um erro de uso inadequado de constante no token atual
static void const_error(ParseState *p, const char *suggestion) {
    diag_message_s(p->diagnostics, p->current_tok.loc, SEV_error,
            "identificadores em maiúsculas são reservados para constantes",
            suggestion);
}

// Processa um único parâmetro e adiciona-o à lista
static void single_parameter(ParseState *p, Params *params) {
    switch(p->current_tok.tipo) {
        case TOK_ident:
            break;
        case TOK_const:
            const_error(p, "Use pelo menos uma letra minúscula em nomes de parâmetro");
            break;
        default:
            diag_unexpected_tok(p->diagnostics, p->current_tok, TOK_ident);
            p->panic = true;
            return;
    }
    StringView name = p->scan.last_texto;
    parse_advance_tok(p); // consome identificador

    Loc param_loc = p->current_tok.loc;
    bool ref = parse_advance_if(p, TOK_ampersand);
    TipoAnota anota;
    Tipo tipo = parse_tipo(p, &anota);
    if(anota == ANOTA_ausente) {
        diag_unexpected_tok_msg(p->diagnostics, p->current_tok,
                "uma anotação de tipo parcial ou completa");
    }
    if(ref && tipo_vetor(tipo)) {
        loc_extend(&param_loc, p->current_tok.loc);
        diag_message_s(p->diagnostics, param_loc, SEV_warning,
                "símbolo '&' redundante",
                "Vetores são sempre passados por referência");
    }
    params_push(params, name, tipo, ref);

    // Cada parâmetro é imediatamente declarado no escopo da função, para que
    // seu uso dentro do corpo da mesma seja reconhecido
    env_declare(&p->env, name, tipo, VALOR_NULO);
}

// Processa uma lista de parâmetros até encontrar um ')', adicionando cada um
// à lista de parâmetros fornecida como argumento (desde que ela não seja nula)
static void parameter_list(ParseState *p, Params *params) {
    bool first = true;
    while(p->current_tok.tipo != TOK_close_paren
            && p->current_tok.tipo != TOK_open_curly
            && p->current_tok.tipo != TOK_end) {
        // Todo parâmetro depois do primeiro deve ser precedido por uma vírgula
        if(!first) {
            if(p->current_tok.tipo != TOK_comma) {
                diag_unexpected_tok(p->diagnostics, p->current_tok, TOK_comma);
                p->panic = true;
                return;
            }
            parse_advance_tok(p); // consome ','
        } else first = false;

        single_parameter(p, params);
    }
    if(!parse_advance_if(p, TOK_close_paren))
        diag_unexpected_tok(p->diagnostics, p->current_tok, TOK_close_paren);
}

Stmt *parse_func_decl(ParseState *p) {
    bool ok = true, redeclared = false;
    parse_advance_tok(p); // consome 'função'
    switch(p->current_tok.tipo) {
        case TOK_ident:
            break;
        case TOK_const:
            const_error(p, "Use pelo menos uma letra minúscula em nomes de função");
            break;
        default:
            diag_unexpected_tok(p->diagnostics, p->current_tok, TOK_ident);
            p->panic = true;
            return NULL;
    }

    StringView name = p->scan.last_texto;
    SymbolId func_sym = env_resolve_current(&p->env, name);
    if(func_sym != NO_SYMBOL) {
        // TODO tornar o diagnóstico de redeclaração mais genérico, de modo a
        // melhor contemplar a questão da declaração de funções
        diag_redeclaration(p->diagnostics, p->current_tok.loc, name, !ok);
        redeclared = true;
    }
    parse_advance_tok(p); // consome identificador
    func_sym = redeclared ? NO_SYMBOL
        : env_declare_func(&p->env, name); // declara função nesse escopo

    if(!parse_advance_expect(p, TOK_open_paren)) return NULL;

    // Processamento da lista de parâmetros. Os parâmetros existem no mesmo
    // escopo que o próprio corpo da função; portanto, esse escopo deve ser
    // inicializado antes desse processsamento
    Params *params = env_get_func_params(&p->env, func_sym);
    env_enter_new_scope(&p->env);
    parameter_list(p, params);
    if(p->panic) {
        // Algo deu errado no processamento sintático da lista de parâmetros
        env_exit_current_scope(&p->env);
        return NULL;
    }

    // Processamos o tipo de retorno aqui
    TipoAnota anota_retorno;
    Tipo retorno = parse_tipo(p, &anota_retorno);
    if(anota_retorno == ANOTA_ausente)
        // Se a anotação for omitida, a função não tem retorno
        retorno = tipo_from_simples(TIPO_vazio);
    env_set_func_return(&p->env, func_sym, retorno);

    // Finalmente, processamos o corpo da função
    p->func = func_sym;
    Stmt *body = parse_block_noscope(p);
    p->func = NO_SYMBOL;

    env_exit_current_scope(&p->env);
    return stmt_func_decl_new(&p->ast, func_sym, body);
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
        if(tipo_contains_s(TIPO_vazio, esperado))
            diag_message_s(p->diagnostics, ret_dat.loc, SEV_error,
                    "não esperava expressão aqui",
                    "A função foi declarada sem valor de retorno");
        else if(!tipo_contains(esperado, ret_dat.tipo))
            diag_unexpected_type(p->diagnostics, ret_dat, esperado);
        return stmt_retorne_new(&p->ast, ret);
    }
    // Expressão foi omitida. A função tem retorno vazio?
    if(!tipo_contains_s(TIPO_vazio, esperado))
        diag_message(p->diagnostics, ret_loc, SEV_error,
                "esperava uma expressão após a palavra-chave 'retorne'");
    return stmt_retorne_new(&p->ast, NULL);
}
