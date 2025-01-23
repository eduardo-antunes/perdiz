#include <stdint.h>
#include "parser.h"
#include "tokens.h"

#include "tipos/core.h"
#include "tipos/arena.h"

#include "diagnostics/core.h"
#include "diagnostics/init_utils.h"

// Processa uma anotação de tipo vetorial
static Tipo vetorial(ParseState *p) {
    int64_t n = 0;
    bool err = false;
    Loc open_square = p->current_tok.loc;
    parse_advance_tok(p); // consome '['

    // Para a especificação do tamanho, qualquer expressão constante e inteira
    // é aceita. A ideia é também permitir a omissão do tamanho
    ExprData tam_dat;
    Expr *tam = parse_expr(p, &tam_dat);
    if(!tipo_contains_s(TIPO_inteiro, tam_dat.tipo) || !tam_dat.is_const) {
        diag_unexpected_type_msg(p->diagnostics, tam_dat,
                "O tamanho do vetor deve ser especificado por uma expressão "
                "inteira e constante");
        err = true;
    } else {
        n = tam->as.inteiro; // aproveita propagação de constantes
        if(n < 0) {
            err = true;
            diag_message(p->diagnostics, tam_dat.loc, SEV_error,
                    "o tamanho do vetor não pode ser negativo");
        } else if((uint64_t) n >= (uint64_t) SIZE_MAX) {
            err = true;
            diag_message(p->diagnostics, tam_dat.loc, SEV_error,
                    "o tamanho do vetor é grande demais para essa arquitetura");
        }
    }
    if(p->current_tok.tipo != TOK_close_square) {
        if(!p->panic) diag_message(p->diagnostics, open_square, SEV_error,
                "colchete aberto não foi fechado");
        p->panic = true;
        return TIPO_INVAL;
    }
    parse_advance_tok(p); // consome ']'
    Tipo interno = parse_tipo(p); // recursão aqui
    return err ? TIPO_INVAL : tipo_vetor_new(&p->tipos, interno, (size_t) n);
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
