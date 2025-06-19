#include <limits.h>

#include "sym.h"
#include "diag.h"
#include "tipos.h"
#include "parser.h"

#include "def/loc.h"
#include "def/tokens.h"

#include "sym/env.h"
#include "string/view.h"

// Processa uma anotação de tipo vetorial
static Tipo vetorial(ParseState *p, TipoData *data) {
    int n = 0;
    bool err = false, estatico = true;
    Loc open_square = p->current_tok.loc;
    parse_advance_tok(p); // consome '['

    // O tamanho do vetor pode ser omitido, o que torna a anotação incompleta
    // e o tipo, consequentemente, não-estático
    if(p->current_tok.tipo == TOK_close_square) {
        estatico = false;
        goto close_square; // oh meu deus, um goto. Queime o herege!
    }

    // Caso não tenha havido omissão, uma expressão inteira e constante é
    // esperada, e a propagação de constantes é aproveitada
    ExprData tam_dat;
    Expr *tam = parse_expr(p, &tam_dat);
    if(!tipo_contains_s(TIPO_inteiro, tam_dat.tipo) || !tam_dat.is_const) {
        diag_unexpected_type_msg(p->diags, tam_dat,
                "uma expressão constante do tipo inteiro");
        err = true;
    } else {
        n = tam->as.inteiro; // aproveita propagação de constantes
        if(n < 0) {
            err = true;
            diag_message(p->diags, tam_dat.loc, SEV_error,
                    "o tamanho do vetor não pode ser negativo");
        } else if(n >= INT_MAX) {
            err = true;
            diag_message(p->diags, tam_dat.loc, SEV_error,
                    "o tamanho do vetor é grande demais");
        }
    }
    loc_extend(&data->loc, tam_dat.loc);
    if(p->current_tok.tipo != TOK_close_square) {
        if(!p->panic) diag_message(p->diags, open_square, SEV_error,
                "colchete aberto não foi fechado");
        p->panic = true;
        return TIPO_INVAL;
    }
close_square:
    loc_extend(&data->loc, p->current_tok.loc);
    parse_advance_tok(p); // consome ']'

    TipoData interno_dat;
    Tipo interno = parse_apenas_tipo(p, &interno_dat); // recursão aqui
    if(err) return TIPO_INVAL;
    loc_extend(&data->loc, interno_dat.loc);

    int tamanho = estatico ? n : -1;
    // Quando o tipo interno é simples, pode-se poupar uma alocação
    return (interno.cat == CAT_simples)
        ? tipo_vs_new(interno.as.simples, tamanho)
        : tipo_vetor_new(&p->tipos, interno, tamanho);
}

static Tipo estrutura(ParseState *p, TipoData *data) {
    StringView name = p->scan.val.texto;
    Symbol sym = env_resolve(&p->env, name);
    if(env_get_categoria(&p->env, sym) != SYM_tipo) {
        data->anota = ANOTA_ausente;
        return TIPO_INVAL;
    }
    parse_advance_tok(p); // consome identificador
    return env_get_tipo(&p->env, sym);
}

static Tipo simple(ParseState *p, TipoSimples t) {
    parse_advance_tok(p);
    return tipo_simples_new(t);
}

Tipo parse_apenas_tipo(ParseState *p, TipoData *data) {
    data->anota = ANOTA_ok;
    data->loc = p->current_tok.loc;
    switch(p->current_tok.tipo) {
        // Tipos simples correspondem a tokens (palavras-chave) específicos
        case TOK_tipo_inteiro: return simple(p, TIPO_inteiro);
        case TOK_tipo_real   : return simple(p, TIPO_real);
        case TOK_tipo_logico : return simple(p, TIPO_logico);
        case TOK_tipo_texto  : return simple(p, TIPO_texto);
        case TOK_tipo_carac  : return simple(p, TIPO_carac);

        case TOK_ident: return estrutura(p, data);
        case TOK_const: return estrutura(p, data);
        case TOK_open_square: return vetorial(p, data);
        default:
            // Não é permitido omitir o tipo aqui
            data->anota = ANOTA_inval;
            if(!p->panic) diag_unexpected_tok_msg(p->diags,
                    p->current_tok, "um tipo");
            p->panic = true;
            return TIPO_INVAL;
    }
}

Tipo parse_tipo(ParseState *p, TipoData *data) {
    if(!parse_advance_if(p, TOK_colon)) {
        data->loc = p->current_tok.loc;
        data->anota = ANOTA_ausente;
        return TIPO_INVAL;
    }
    return parse_apenas_tipo(p, data);
}
