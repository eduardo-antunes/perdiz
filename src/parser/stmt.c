#include <stddef.h>
#include <stdint.h>

#include "parser.h"
#include "tokens.h"
#include "strings/view.h"

#include "diagnostics/core.h"
#include "diagnostics/init_utils.h"

#include "tipos/core.h"
#include "tipos/arena.h"

#include "symbols/env.h"
#include "symbols/core.h"

#include "ast/stmt/arena.h"
#include "ast/stmt/init_utils.h"

Stmt *parse_seja(ParseState *p) {
    parse_advance_tok(p); // consome 'seja'

    bool is_const;
    switch(p->current_tok.tipo) {
        case TOK_ident: is_const = false; break;
        case TOK_const: is_const = true; break;
        default:
            if(!p->panic) diag_unexpected_tok_msg(p->diagnostics,
                    p->current_tok, "um identificador");
            p->panic = true;
            return NULL;
    }
    StringView name = p->scan.last_texto;
    SymbolId sym = env_resolve_current(&p->env, name);
    if(sym != NO_SYMBOL)
        diag_redeclaration(p->diagnostics, p->current_tok.loc, name, is_const);
    parse_advance_tok(p); // consome identificador
    Tipo tipo_anotado = parse_tipo(p); // potencial anotação de tipo

    if(p->current_tok.tipo != TOK_equal) {
        if(!p->panic) diag_unexpected_tok(p->diagnostics, p->current_tok,
                TOK_equal);
        p->panic = true;
        return NULL;
    }
    parse_advance_tok(p); // consome '='

    ExprData expr_data;
    Expr *expr = parse_expr(p, &expr_data);
    if(expr == NULL) return NULL; // malformação sintática
    // Checamos se o tipo é compatível com o tipo anotado
    if(!tipo_contains(tipo_anotado, expr_data.tipo)) {
        diag_unexpected_type(p->diagnostics, expr_data.loc, expr_data.tipo,
                tipo_anotado);
        expr_data.tipo = TIPO_INVAL; // para indicar o erro
    }

    if(!expr_data.is_const && is_const)
        // Espera-se que uma constante seja inicializada com uma expressão constante
        // TODO criar um tipo específico de diagnóstico para isso
        diag_message(p->diagnostics, expr_data.loc, SEV_error,
                "esperava uma expressão constante aqui");

    // Criamos um novo símbolo no ambiente atual com o tipo da expressão
    // processada e retornamos a declaração
    sym = env_declare(&p->env, name, tipo_inval(tipo_anotado)
            ? expr_data.tipo : tipo_anotado);
    return stmt_seja_new(&p->stmts, sym, expr);
}

// Processa uma atribuição de variável. É essencialmente uma versão mais simples
// do processamento de declarações. Parte de um ponto onde tanto o símbolo a ser
// atribuído quanto o '=' já foram processados
static Stmt *atrib(ParseState *p, SymbolId sym, bool err) {
    ExprData expr_data;
    Expr *expr = parse_expr(p, &expr_data);
    if(expr == NULL) return NULL;
    // Verificação de tipos. Um erro só é reportado se outro já não tiver
    // ocorrido antes mesmo da invocação dessa função
    Tipo esperado = env_get_tipo(&p->env, sym);
    if(!err && !tipo_contains(esperado, expr_data.tipo)) {
        diag_unexpected_type(p->diagnostics, expr_data.loc, expr_data.tipo,
                esperado);
        return NULL;
    }
    // Literalmente só isso. Que beleza, não?
    return stmt_atrib_new(&p->stmts, sym, expr);
}

// Processa uma instrução iniciada por um identificador ou constante
// Pode ser tanto uma atribuição quanto uma chamada de função
Stmt *parse_ident_stmt(ParseState *p) {
    Token ident_tok = p->current_tok;
    bool is_const = (ident_tok.tipo == TOK_const);
    StringView name = p->scan.last_texto;
    parse_advance_tok(p); // consome identificador

    switch(p->current_tok.tipo) {
        case TOK_equal:
            parse_advance_tok(p); // consome '='
            SymbolId sym = env_resolve(&p->env, name);
            if(sym == NO_SYMBOL)
                // Atribuição a uma variável/constante inexistente
                diag_undefined_ref(p->diagnostics, ident_tok.loc, name,
                        is_const);
            else if(is_const)
                // Tentativa inválida de alterar o valor de uma constante
                diag_const_atrib(p->diagnostics, ident_tok.loc, name);
            return atrib(p, sym, is_const);

        default:
            // O identificador é simplesmente um token inesperado
            if(!p->panic) diag_unexpected_tok_msg(p->diagnostics, ident_tok,
                    "uma instrução qualquer");
            p->panic = true;
            return NULL;
    }
}

Tipo parse_tipo(ParseState *p) {
    Loc open_square;
    switch(p->current_tok.tipo) {
        // Anotações de tipo simples -> palavras-chave específicas
        case TOK_tipo_inteiro: parse_advance_tok(p); return mk_tipo(TIPO_inteiro);
        case TOK_tipo_real   : parse_advance_tok(p); return mk_tipo(TIPO_real);
        case TOK_tipo_logico : parse_advance_tok(p); return mk_tipo(TIPO_logico);
        case TOK_tipo_texto  : parse_advance_tok(p); return mk_tipo(TIPO_texto);

        // Anotação de tipo vetorial
        case TOK_open_square:
            open_square = p->current_tok.loc;
            parse_advance_tok(p); // consome '['
            // No momento, apenas tokens de número inteiro são permitidos aqui.
            // Futuramente, no entanto, a ideia é permitir qualquer expressão
            // inteira constante positiva
            if(p->current_tok.tipo != TOK_inteiro) {
                if(!p->panic) diag_unexpected_tok(p->diagnostics,
                        p->current_tok, TOK_inteiro);
                p->panic = true;
                return TIPO_INVAL;
            }
            uint64_t n = p->scan.last_integral;
            if(n >= (uint64_t) SIZE_MAX) {
                // Esse é um erro extremamente raro na prática, mas que ainda
                // assim vale a pena tratar. Afinal de contas, vai que acontece
                diag_message(p->diagnostics, p->current_tok.loc, SEV_error,
                        "tamanho grande demais para um vetor nessa arquitetura");
                n = 0; // apenas para manter a compilação funcionando
            }
            parse_advance_tok(p); // consome inteiro
            if(p->current_tok.tipo != TOK_close_square) {
                if(!p->panic) diag_message(p->diagnostics, open_square,
                        SEV_error, "colchete aberto não foi fechado");
                p->panic = true;
                return TIPO_INVAL;
            }
            parse_advance_tok(p); // consome ']'
            // Anotações de vetor podem estar arbitrariamente aninhadas. Por
            // isso, essa função é recursiva
            return tipo_vetor_new(&p->tipos, parse_tipo(p), (size_t) n);

        default:
            // Anotação possivelmente foi omitida. Cabe ao invocador decidir se
            // isso é aceitável. Note que uma anotação inválida e uma omitida dá
            // basicamente na mesma
            return TIPO_INVAL;
    }
}
