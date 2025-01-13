#include "parser.h"

// A estratégia de recuperação de erros usada no parser é simples: quando o
// parser está em pânico, o que é causado por erros de má formação sintática no
// código, ele ignora todos os tokens até atingir um ponto de sincronização, que
// é qualquer token que inicie uma instrução de modo válido ou seja de outra
// maneira significativo na análise. Os pontos de sincronização a serem usados
// dependem do tipo de bloco em que se está, de modo que há várias funções de
// sincronização; todas começam com o prefixo parse_sync

#define BASE_SYNC_POINT  \
    TOK_open_curly:      \
    case TOK_seja:       \
    case TOK_se:         \
    case TOK_escolha:    \
    case TOK_enquanto:   \
    case TOK_para:       \
    case TOK_end

void parse_sync_global(ParseState *p) {
    while(p->panic) {
        switch(p->current_tok.tipo) {
            case BASE_SYNC_POINT:
                p->panic = false;
                break;
            default:
                parse_advance_tok(p);
        }
    }
}

void parse_sync_local(ParseState *p) {
    while(p->panic) {
        switch(p->current_tok.tipo) {
            case BASE_SYNC_POINT:
            case TOK_close_curly:
                p->panic = false;
                break;
            default:
                parse_advance_tok(p);
        }
    }
}

#undef BASE_SYNC_POINT
