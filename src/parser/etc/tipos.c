#include "parser.h"
#include "tokens.h"

#include "tipos/core.h"
#include "tipos/arena.h"

#include "diagnostics/core.h"
#include "diagnostics/init_utils.h"

// Processa uma anotação de tipo vetorial
static Tipo vetorial(ParseState *p) {
    Loc open_square = p->current_tok.loc;
    parse_advance_tok(p); // consome '['
    // No momento, apenas literais inteiros são aceitos aqui. No futuro,
    // a ideia é permitir qualquer expressão inteira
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
        if(!p->panic) diag_message(p->diagnostics, open_square, SEV_error,
                "colchete aberto não foi fechado");
        p->panic = true;
        return TIPO_INVAL;
    }
    parse_advance_tok(p); // consome ']'
    return tipo_vetor_new(&p->tipos, parse_tipo(p), (size_t) n);
}

Tipo parse_tipo(ParseState *p) {
    switch(p->current_tok.tipo) {
// Daqui uns meses vou olhar esse trechinho de código e não entender. Que pena!
// Caso você por acaso não seja eu, sinto muito
#  define R(t)                \
    case TOK_tipo_##t:        \
        parse_advance_tok(p); \
        return mk_tipo(TIPO_##t)
        R(inteiro); R(real); R(logico); R(texto);
#  undef R
    case TOK_open_square:
        return vetorial(p);
    default:
        // Anotação de tipo foi omitida; cabe ao invocador decidir se isso é
        // ou não aceitável, então não reportamos erro nenhum aqui
        return TIPO_INVAL;
    }
}
