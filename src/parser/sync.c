#include <stdbool.h>
#include "tokens.h"
#include "parser.h"

// Checa se estamos em um ponto de sincronização "universal"
static bool at_sync(ParseState *p) {
    switch(p->current_tok.tipo) {
            // Esses tokens são aqueles que iniciam instruções individuais de
            // maneira válida. São uma escolha segura para pontos de
            // sincronização em todos os tipos de blocos
            case TOK_seja:
            case TOK_open_curly:
            case TOK_se:
            case TOK_escolha:
            case TOK_enquanto:
            case TOK_para:
            case TOK_end:
                return true;
            default:
                return false;
    }
}

void parse_sync_global(ParseState *p) {
    while(p->panic && !at_sync(p))
        parse_advance_tok(p);
    p->panic = false;
}

void parse_sync_local(ParseState *p) {
    while(p->panic && !at_sync(p)) {
        switch(p->current_tok.tipo) {
            case TOK_open_curly:
            case TOK_close_curly:
                p->panic = false;
                break;
            default:
                parse_advance_tok(p);
        }
    }
    p->panic = false;
}

void parse_sync_b(ParseState *p, TipoBloco bloco) {
    typedef void (*ParseSyncFn)(ParseState *);
    static ParseSyncFn sync_b [NUM_BLOCOS] = {
        [ BLOCO_global ] = parse_sync_global,
        [ BLOCO_local  ] = parse_sync_local,
    };
    sync_b[bloco](p);
}

void parse_sync_escolha(ParseState *p) {
    while(p->panic) {
        switch(p->current_tok.tipo) {
            case TOK_close_curly:
            case TOK_caso:
            case TOK_padrao:
                p->panic = false;
                break;
            default:
                parse_advance_tok(p);
        }
    }
    p->panic = false;
}
