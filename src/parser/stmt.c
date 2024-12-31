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

#include "utils/vec_arena.h"
#include "utils/vec.h"

// Processa uma declaração de variável/constante
static Stmt *seja(ParseState *p) {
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
        if(!p->panic) diag_unexpected_tok2(p->diagnostics, p->current_tok,
                TOK_equal);
        p->panic = true;
        return NULL;
    }
    parse_advance_tok(p); // consome '='

    ExprData expr_data;
    Expr *expr = parse_expr(p, &expr_data);
    if(expr == NULL) return NULL; // malformação sintática
    // Checamos se o tipo é compatível com o tipo anotado
    if(!tipo_compat(tipo_anotado, expr_data.tipo)) {
        diag_unexpected_type2(p->diagnostics, expr_data.loc, expr_data.tipo,
                tipo_anotado);
        expr_data.tipo = TIPO_NULO; // para indicar o erro
    }

    if(!expr_data.is_const && is_const)
        // Espera-se que uma constante seja inicializada com uma expressão constante
        // TODO criar um tipo específico de diagnóstico para isso
        diag_message(p->diagnostics, expr_data.loc, SEV_error,
                "esperava uma expressão constante aqui");

    // Criamos um novo símbolo no ambiente atual com o tipo da expressão
    // processada e retornamos a declaração
    sym = env_declare(&p->env, name, tipo_invalido(tipo_anotado)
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
    if(!err && !tipo_compat(esperado, expr_data.tipo)) {
        diag_unexpected_type2(p->diagnostics, expr_data.loc, expr_data.tipo,
                esperado);
        return NULL;
    }
    // Literalmente só isso. Que beleza, não?
    return stmt_atrib_new(&p->stmts, sym, expr);
}

// Processa uma instrução iniciada por um identificador ou constante
// Pode ser tanto uma atribuição quanto uma chamada de função
static Stmt *ident_stmt(ParseState *p) {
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

// Processa uma instrução qualquer, de acordo com o tipo de bloco em que se encontra
static Stmt *single_stmt(ParseState *p, TipoBloco bloco) {
    // Por enquanto, ignoramos o tipo de bloco. Mas isso vai ser relevante no
    // futuro, pois nem toda instrução é válida em todo lugar
    switch(p->current_tok.tipo) {
        case TOK_se   : return parse_se(p);
        case TOK_seja : return seja(p);
        case TOK_ident: return ident_stmt(p);
        case TOK_const: return ident_stmt(p); // erro, sempre

        default:
            if(!p->panic) diag_unexpected_tok_msg(p->diagnostics, p->current_tok,
                    "uma instrução qualquer");
            p->panic = true;
            return NULL;
    }
}

Stmt *parse_block(ParseState *p, TipoBloco bloco) {
    GenericVec *statements = vec_arena_new(&p->vecs);

    // Caso o bloco não seja global, deve começar com '{' e iniciar um novo
    // escopo para amarrações próprias
    if(bloco != BLOCO_GLOBAL) {
        if(p->current_tok.tipo != TOK_open_curly) {
            if(!p->panic) diag_unexpected_tok2(p->diagnostics, p->current_tok,
                    TOK_open_curly);
            p->panic = true;
            return NULL;
        }
        parse_advance_tok(p); // consome '{'
        env_enter_new_scope(&p->env);
    }
    while(p->current_tok.tipo != TOK_end && (bloco == BLOCO_GLOBAL
                || p->current_tok.tipo != TOK_close_curly)) {
        // Processamos cada instrução individual aqui
        Stmt *stmt = single_stmt(p, bloco);
        if(stmt == NULL) {
            parse_sync(p);
            continue; // passamos para a próxima
        }
        // Adicionamos a nova instrução à lista
        generic_vec_push(statements, stmt);
    }
    // Caso o bloco não seja global, deve encerrar com '}' e fechar o escopo
    if(bloco != BLOCO_GLOBAL) {
        env_exit_current_scope(&p->env);
        if(p->current_tok.tipo != TOK_close_curly) {
            if(!p->panic) diag_unexpected_tok2(p->diagnostics, p->current_tok,
                    TOK_close_curly);
            p->panic = true;
            return NULL;
        }
        parse_advance_tok(p); // consome '}'
    }
    return stmt_block_new(&p->stmts, statements);
}

Stmt *parse_prog(ParseState *p) {
    parse_advance_tok(p); // pega o token inicial
    return parse_block(p, BLOCO_GLOBAL);
}

// Retorna o tipo simples apropriado para o token de tipo
static inline TipoSimples tipo_from_tok(TipoToken tok) {
    switch(tok) {
        case TOK_tipo_inteiro: return TIPO_inteiro;
        case TOK_tipo_real   : return TIPO_real;
        case TOK_tipo_logico : return TIPO_logico;
        case TOK_tipo_texto  : return TIPO_texto;
        default: return TIPO_invalido;
    }
}

Tipo parse_tipo(ParseState *p) {
    Loc open_square;
    switch(p->current_tok.tipo) {
        // Anotações de tipo simples -> palavras-chave específicas
        case TOK_tipo_inteiro:
        case TOK_tipo_real:
        case TOK_tipo_logico:
        case TOK_tipo_texto:
            parse_advance_tok(p); // consome token de anotação
            TipoSimples tipo = tipo_from_tok(p->current_tok.tipo);
            return tipo_simples_get(tipo);

        // Anotação de tipo vetorial
        case TOK_open_square:
            open_square = p->current_tok.loc;
            parse_advance_tok(p); // consome '['
            // No momento, apenas tokens de número inteiro são permitidos aqui.
            // Futuramente, no entanto, a ideia é permitir qualquer expressão
            // inteira constante positiva
            if(p->current_tok.tipo != TOK_inteiro) {
                if(!p->panic) diag_unexpected_tok2(p->diagnostics,
                        p->current_tok, TOK_inteiro);
                p->panic = true;
                return TIPO_NULO;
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
                return TIPO_NULO;
            }
            parse_advance_tok(p); // consome ']'
            // Anotações de vetor podem estar arbitrariamente aninhadas. Por
            // isso, essa função é recursiva
            return tipo_vetor_get(&p->tipos, parse_tipo(p), (size_t) n);

        default:
            // Anotação possivelmente foi omitida. Cabe ao invocador decidir se
            // isso é aceitável. Note que uma anotação inválida e uma omitida dá
            // basicamente na mesma
            return TIPO_NULO;
    }
}
