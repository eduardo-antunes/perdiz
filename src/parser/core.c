#include "utils/arena.h"
#include "tipos/arena.h"
#include "ast/stmt/arena.h"
#include "ast/expr/arena.h"

#include "strings/repo.h"
#include "symbols/core.h"
#include "symbols/env.h"

#include "diagnostics/init_utils.h"

#include "tokens.h"
#include "scanner.h"
#include "parser.h"

void parse_init(ParseState *p, StringRepo *strings,
        DiagnosticVec *diagnostics, const char *source_code) {
    // Referências para estruturas externas
    p->strings = strings;
    p->diagnostics = diagnostics;

    // Alocadores de memória
    vec_arena_init(&p->vecs);
    expr_arena_init(&p->expr_ar, &p->vecs);
    stmt_arena_init(&p->stmt_ar, &p->vecs);
    tipo_arena_init(&p->tipo_ar);

    scan_init(&p->scan, strings, diagnostics, source_code);
    p->current_tok.tipo = TOK_erro; // não fazemos o cache de imediato
    env_init(&p->env);
    p->panic = p->error = false;
}

SymTable parse_free(ParseState *p) {
    vec_arena_free(&p->vecs);
    expr_arena_free(&p->expr_ar);
    stmt_arena_free(&p->stmt_ar);
    tipo_arena_free(&p->tipo_ar);
    // Desalocamos o contexto semântico retornando a tabela de símbolos
    return env_free(&p->env);
}

void parse_advance_tok(ParseState *p) {
    // Avança ignorando erros graves do scanner (o próprio os reporta)
    do p->current_tok = scan_get_token(&p->scan);
    while(p->current_tok.tipo == TOK_erro);
}

void parse_sync(ParseState *p) {
    if(!p->panic) return; // não estamos em pânico
    bool ok = false;
    parse_advance_tok(p); // consome o primeiro token incondicionalmente
    while(!ok) {
        switch(p->current_tok.tipo) {
            // Pontos de sincronização que iniciam instruções
            case TOK_open_curly:
            case TOK_se:
            case TOK_seja:
            case TOK_senao:
            case TOK_escolha:
            case TOK_caso:
            case TOK_padrao:
            case TOK_enquanto:
            case TOK_estrutura:
            case TOK_para:
            case TOK_funcao:
            case TOK_end:
                ok = true;
                break;
            // Pontos de sincronização que terminam instruções (devem
            // ser consumidos)
            case TOK_close_curly:
            case TOK_semi:
                parse_advance_tok(p);
                ok = true;
                break;

            // Consome tokens enquanto não chega a um ponto de sincronização
            default:
                parse_advance_tok(p);
        }
    }
    p->panic = false; // sai do pânico
}
