#include <stddef.h>
#include <stdint.h>

#include "parser.h"
#include "symbols/core.h"
#include "tokens.h"

#include "ast/stmt/arena.h"
#include "ast/stmt/init_utils.h"

#include "diagnostics/core.h"
#include "diagnostics/init_utils.h"

#include "tipos/core.h"
#include "tipos/arena.h"

#include "strings/core.h"
#include "symbols/env.h"

Tipo parse_tipo(ParseState *p) {
    Loc open_square;
    switch(p->current_tok.tipo) {
        // Anotações de tipo simples -> palavras-chave específicas
        case TOK_tipo_inteiro:
            parse_advance_tok(p); // consome 'inteiro'
            return tipo_simples_get(TIPO_inteiro);
        case TOK_tipo_real:
            parse_advance_tok(p); // consome 'real'
            return tipo_simples_get(TIPO_real);
        case TOK_tipo_logico:
            parse_advance_tok(p); // consome 'lógico'
            return tipo_simples_get(TIPO_logico);
        case TOK_tipo_texto:
            parse_advance_tok(p); // consome 'texto'
            return tipo_simples_get(TIPO_texto);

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
            if(n >= SIZE_MAX) {
                // Esse é um erro extremamente raro na prática, mas que ainda
                // assim vale a pena tratar
                diag_message(p->diagnostics, p->current_tok.loc, SEV_error,
                        "vetor é grande demais");
                n = 0; // apenas para manter as compilação funcionando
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
            return tipo_vetor_get(&p->tipo_ar, parse_tipo(p), (size_t) n);

        default:
            // Anotação possivelmente foi omitida. Cabe ao invocador decidir se
            // isso é aceitável. Note que uma anotação inválida e uma omitida dá
            // basicamente na mesma
            return TIPO_NULO;
    }
}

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
    const StringView *name = p->scan.last_texto;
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

    // Espera-se que uma constante seja inicializada com uma expressão constante
    if(!expr_data.is_const && is_const) {
        // Depois, uma possibilidade seria criar um diagnóstico customizado
        // para essa situação específica
        diag_message(p->diagnostics, expr_data.loc, SEV_error,
                "esperava uma expressão constante aqui");
    }

    // Criamos um novo símbolo no ambiente atual com o tipo da expressão
    // processada e retornamos a declaração
    SymbolId sym = env_declare(&p->env, name, tipo_invalido(tipo_anotado)
            ? expr_data.tipo : tipo_anotado);
    return stmt_seja_new(&p->stmt_ar, sym, expr);
}

// Tipos de blocos de instrução
typedef enum {
    BLOCO_GLOBAL = 0,
    BLOCO_LOCAL,
} TipoBloco;

// Processa uma instrução qualquer, de acordo com o tipo de bloco em que se encontra
static Stmt *single_stmt(ParseState *p, TipoBloco bloco) {
    // Por enquanto, ignoramos o tipo de bloco. Mas isso vai ser relevante no
    // futuro, pois nem toda instrução é válida em todo lugar
    switch(p->current_tok.tipo) {
        case TOK_seja: return seja(p);
        default:
            if(!p->panic) diag_unexpected_tok_msg(p->diagnostics, p->current_tok,
                    "uma instrução qualquer");
            p->panic = true;
            return NULL;
    }
}

// Processa um bloco de um tipo específico
static Stmt *block(ParseState *p, TipoBloco bloco) {
    size_t num_stmts = 0;
    Stmt **statements = NULL;

    // Caso o bloco não seja global, deve começar com '{'
    if(bloco != BLOCO_GLOBAL) {
        if(p->current_tok.tipo != TOK_open_curly) {
            if(!p->panic) diag_unexpected_tok2(p->diagnostics, p->current_tok,
                    TOK_open_curly);
            p->panic = true;
            return NULL;
        }
        parse_advance_tok(p); // consome '{'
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
        Stmt **new_stmt = stmt_arena_get_new_ptr(&p->stmt_ar);
        *new_stmt = stmt;
        // Supõe-se aqui que os ponteiros serão alocados sequencialmente
        if(num_stmts == 0) statements = new_stmt;
        num_stmts += 1;
    }
    // Caso o bloco não seja global, deve encerrar com '}'
    if(bloco != BLOCO_GLOBAL) {
        if(p->current_tok.tipo != TOK_close_curly) {
            if(!p->panic) diag_unexpected_tok2(p->diagnostics, p->current_tok,
                    TOK_close_curly);
            p->panic = true;
            return NULL;
        }
        parse_advance_tok(p); // consome '}'
    }
    return stmt_block_new(&p->stmt_ar, statements, num_stmts);
}

Stmt *parse_prog(ParseState *p) {
    parse_advance_tok(p); // pega o token inicial
    return block(p, BLOCO_GLOBAL);
}

