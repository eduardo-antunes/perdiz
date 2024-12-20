#include "tipos/arena.h"
#include "ast/expr/arena.h"

#include "strings/repo.h"
#include "symbols/core.h"
#include "symbols/env.h"

#include "diagnostics/utils.h"

#include "tokens.h"
#include "scanner.h"
#include "parser.h"

void parse_init(ParseState *p, StringRepo *strings,
        DiagnosticVec *diagnostics) {
    // Inicializamos todos os alocadores de memória aqui. Posteriormente,
    // podemos recebê-los como parâmetros
    expr_arena_init(&p->expr_ar);
    tipo_arena_init(&p->tipo_ar);
    string_repo_init(&p->strings);

    // Contexto léxico. Não fazemos o cache do token atual de imediato.
    // Seguindo o padrão das outras estruturas de dados no compilador, o
    // estado de processamento sintático começa vazio
    scan_init(&p->scan, &p->strings, diagnostics);
    p->current_tok.tipo = TOK_erro;

    // Contexto semântico e diagnósticos
    env_init(&p->env);
    p->diagnostics = diagnostics;

    p->panic = p->error = false;
}

void parse_free(ParseState *p) {
    // No momento, simplesmente desalocamos tudo. Posteriormente, devemos
    // retornar algumas coisas em vez disso
    expr_arena_free(&p->expr_ar);
    tipo_arena_free(&p->tipo_ar);
    string_repo_free(&p->strings);

    // A tabela de símbolos, em particular, deveria ser retornada
    SymTable table = env_free(&p->env);
    sym_table_free(&table);

    parse_init(p, &p->strings, p->diagnostics); // estado vazio bem definido
}

Expr *parse_prog(ParseState *p, const char *source_code) {
    scan_set_source(&p->scan, source_code);
    parse_advance_tok(p); // pega o token inicial

    Expr *expr = parse_expr(p, NULL);
    if(p->current_tok.tipo != TOK_end) {
        diagnostic_push_unexpected_tok_msg(p->diagnostics, p->current_tok,
                "uma instrução qualquer");
        return NULL;
    }
    return expr;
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
