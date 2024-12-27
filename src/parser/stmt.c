#include "parser.h"
#include "symbols/core.h"
#include "tokens.h"

#include "ast/stmt/arena.h"
#include "ast/stmt/init_utils.h"

#include "diagnostics/core.h"
#include "diagnostics/init_utils.h"

#include "strings/core.h"
#include "symbols/env.h"

// Processa uma declaração de variável/constante
// seja {identificador} = {expressão}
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

    static const TipoToken eq[] = { TOK_equal };
    if(p->current_tok.tipo != TOK_equal) {
        if(!p->panic) diag_unexpected_tok(p->diagnostics, p->current_tok, eq, 1);
        p->panic = true;
        return NULL;
    }
    parse_advance_tok(p); // consome '='

    ExprData expr_data;
    Expr *expr = parse_expr(p, &expr_data);
    if(expr == NULL) return NULL; // malformação sintática

    // Criamos um novo símbolo no ambiente atual com o tipo da expressão
    // processada e retornamos a declaração
    SymbolId sym = env_declare(&p->env, name, expr_data.tipo);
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
            static TipoToken open_curly[] = { TOK_open_curly };
            if(!p->panic) diag_unexpected_tok(p->diagnostics, p->current_tok,
                    open_curly, 1);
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
            static TipoToken close_curly[] = { TOK_close_curly };
            if(!p->panic) diag_unexpected_tok(p->diagnostics, p->current_tok,
                    close_curly, 1);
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

