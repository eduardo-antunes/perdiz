#include <stdarg.h>

#include "tokens.h"
#include "scanner.h"
#include "parser.h"

#include "strings/repo.h"
#include "symbols/core.h"
#include "symbols/env.h"

#include "tipos/arena.h"
#include "ast/stmt/arena.h"
#include "ast/expr/arena.h"
#include "utils/vec_arena.h"

void parse_init(ParseState *p, StringRepo *strings,
        DiagnosticVec *diagnostics, const char *source_code) {
    p->strings = strings;
    p->diagnostics = diagnostics;

    vec_arena_init(&p->vecs);
    expr_arena_init(&p->exprs);
    stmt_arena_init(&p->stmts);
    tipo_arena_init(&p->tipos);

    scan_init(&p->scan, strings, diagnostics, source_code);
    p->current_tok.tipo = TOK_erro; // não fazemos o cache de imediato
    env_init(&p->env);
    p->panic = false;
}

SymTable parse_free(ParseState *p) {
    vec_arena_free(&p->vecs);
    expr_arena_free(&p->exprs);
    stmt_arena_free(&p->stmts);
    tipo_arena_free(&p->tipos);
    // Desalocamos o contexto semântico retornando a tabela de símbolos
    return env_free(&p->env);
}

void parse_advance_tok(ParseState *p) {
    // Avança ignorando erros graves do scanner (o próprio os reporta)
    do p->current_tok = scan_get_token(&p->scan);
    while(p->current_tok.tipo == TOK_erro);
}

void parse_sync(ParseState *p, TipoBloco bloco) {
    // NOTA: possivelmente, uma pilha de tipos de blocos poderiam ser
    // acrescentada ao estado do processamento sintático. Isso eliminaria a
    // a necessidade de receber isso como um parâmetro aqui
    while(p->panic) {
        switch(p->current_tok.tipo) {
            // Tokens de início e finalização de blocos não globais
            case TOK_open_curly:
            case TOK_close_curly:
                if(bloco != BLOCO_GLOBAL) p->panic = false;
                else parse_advance_tok(p);
                break;

            // Palavras-chave válidas apenas dentro de blocos de escolha
            case TOK_caso:
            case TOK_padrao:
                if(bloco == BLOCO_ESCOLHA) p->panic = false;
                else parse_advance_tok(p);
                break;

            // Esses tokens são aqueles que iniciam instruções individuais de
            // maneira válida. São uma escolha segura para pontos de
            // sincronização em todos os tipos de blocos
            case TOK_seja:
            case TOK_se:
            case TOK_escolha:
            case TOK_enquanto:
            case TOK_para:
            case TOK_end:
                p->panic = false;
                break;
            default:
                parse_advance_tok(p);
        }
    }
}

Stmt *parse_prog(ParseState *p) {
    parse_advance_tok(p); // pega o token inicial
    return parse_block(p, BLOCO_GLOBAL);
}
