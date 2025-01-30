#include <stdint.h>
#include "parser.h"
#include "tokens.h"

#include "tipos/core.h"
#include "tipos/arena.h"

#include "diagnostics/core.h"
#include "diagnostics/init_utils.h"

// Processa uma anotação de tipo vetorial
static Tipo vetorial(ParseState *p, TipoAnota *anota) {
    int64_t n = 0;
    bool err = false;
    Loc open_square = p->current_tok.loc;
    parse_advance_tok(p); // consome '['

    // O tamanho do vetor pode ser omitido, o que torna a anotação incompleta
    if(p->current_tok.tipo == TOK_close_square) {
        if(anota != NULL) *anota = ANOTA_parcial;
        goto close_square; // oh meu deus, um goto. Queime o herege!
    }

    // Caso não tenha havido omissão, uma expressão inteira e constante é
    // esperada, e a propagação de constantes é aproveitada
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
close_square: parse_advance_tok(p); // consome ']'

    TipoAnota anota_interno;
    Tipo interno = parse_tipo(p, &anota_interno); // recursão aqui
    if(anota_interno == ANOTA_ausente) *anota = ANOTA_parcial;
    else if(anota_interno == ANOTA_parcial) {
        // Anotações internas não podem ser parciais. Podem apenas ser completas
        // ou omitidas (nesse caso, a anotação como um todo é incompleta)
        diag_unexpected_tok_msg(p->diagnostics, p->current_tok,
                "uma anotação de tipo completa e válida");
        err = true;
    }
    if(err) return TIPO_INVAL;
    return tipo_vetor_new(&p->tipos, interno, (size_t) n);
}

Tipo parse_tipo(ParseState *p, TipoAnota *anota) {
    // Anotação é considerada completa até que se prove o contrário
    if(anota != NULL) *anota = ANOTA_completa;

    switch(p->current_tok.tipo) {
        // Tipos simples correspondem a tokens (palavras-chave) específicos
        case TOK_tipo_inteiro : parse_advance_tok(p); return mk_tipo(TIPO_inteiro);
        case TOK_tipo_real    : parse_advance_tok(p); return mk_tipo(TIPO_real);
        case TOK_tipo_logico  : parse_advance_tok(p); return mk_tipo(TIPO_logico);
        case TOK_tipo_texto   : parse_advance_tok(p); return mk_tipo(TIPO_texto);
        case TOK_tipo_carac   : parse_advance_tok(p); return mk_tipo(TIPO_carac);

        case TOK_open_square: return vetorial(p, anota);
        default:
            // Anotação de tipo foi omitida. Cabe ao invocador decidir se isso é
            // aceitável no seu contexto específico
            if(anota != NULL) *anota = ANOTA_ausente;
            return TIPO_INVAL;
    }
}
