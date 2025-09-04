/*
Esse arquivo é parte do compilador da linguagem perdiz.
Copyright (C) 2025  Eduardo Antunes S. Vieira <eduardoantunes986@gmail.com>

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include <limits.h>

#include "sym.h"
#include "diag.h"
#include "tipos.h"
#include "parser.h"

#include "def/attr.h"
#include "def/loc.h"
#include "def/tokens.h"

#include "sym/env.h"
#include "string/view.h"

static Tipo parse_apenas_tipo_ext(ParseState *p, Loc *loc,
        int *depth, bool var_size);

// Valida o tamanho de um vetor, reportando erros
static void valida_tam(DiagVec *diags, Loc tam_loc, int tam, bool *ok) {
    const char *msg1 = "o tamanho do vetor não pode ser negativo";
    const char *msg2 = "o tamanho do vetor é grande demais";
    if(tam < 0) {
        diag_message(diags, tam_loc, SEV_error, msg1);
        *ok = false; return;
    }
    if(tam >= INT_MAX) {
        diag_message(diags, tam_loc, SEV_error, msg2);
        *ok = false; return;
    }
}

typedef struct {
    ExprData dat;
    bool var_size;
} TamData;

// Processa a especificação de tamanho de um vetor
static Expr *parse_tam(ParseState *p, TamData *tam_dat) {
    if(p->current_tok.tipo == TOK_ident) {
        StringView name = p->scan.val.texto;
        if(env_resolve_current(&p->env, name) == NO_SYMBOL)
            diag_message(p->diags, p->current_tok.loc, SEV_error,
                    "não é um parâmetro da função");
    }
    return parse_optexpr(p, &tam_dat->dat);
}

// Processa um tipo vetorial
static Tipo vetorial(ParseState *p, Loc *loc, int *depth, bool var_size) {
    int n = -1;
    bool ok = true;
    Loc square_loc = p->current_tok.loc;

    TamData tam_dat = { .var_size = var_size };
    Expr *tam = parse_delims(p,
            TOK_open_square, TOK_close_square,
            (ParseFn)parse_tam, &tam_dat, loc,
            "colchete aberto não foi fechado");
    ExprData tam_expr_dat = tam_dat.dat;
    if(p->panic) return TIPO_INVAL;
    loc_extend(&square_loc, p->current_tok.loc);

    if(tam != NULL) {
        // Tamanho do vetor foi especificado => ele é estático
        if(!tipo_contains_s(TIPO_inteiro, tam_expr_dat.tipo)
                || (!var_size && !tam_expr_dat.is_const)) {
            const char *msg = (!var_size && !tam_expr_dat.is_const)
                ? "uma expressão constante do tipo inteiro"
                : "uma expressão constante ou parâmetro do tipo inteiro";
            diag_unexpected_type_msg(p->diags, tam_expr_dat, msg);
            ok = false;
        } else if(tam_expr_dat.is_const) {
            n = tam->as.inteiro; // aproveita propagação de constantes
            valida_tam(p->diags, tam_expr_dat.loc, n, &ok);
        }
        loc_extend(loc, tam_expr_dat.loc);
    } else if(*depth > 0)
        // Não especificar o tamanho para qualquer dimensão após a primeira é
        // um erro
        diag_message_s(p->diags, square_loc, SEV_error,
                "apenas o tamanho da primeira dimensão pode ser omitido",
                "Especifique o tamanho entre os colchetes");

    *depth += 1;
    Loc interno_loc;
    Tipo interno = parse_apenas_tipo_ext(p, &interno_loc, depth, var_size);
    if(!ok || tipo_inval(interno)) return TIPO_INVAL;
    loc_extend(loc, interno_loc);

    // Quando o tipo interno é simples, deve-se empregar um vetor simples
    return (interno.cat == CAT_simples)
        ? tipo_vs_new(interno.as.simples, n)
        : tipo_vetor_new(&p->tipos, interno, n);
}

static Tipo estrut(ParseState *p, Loc *loc) {
    StringView name = parse_id(p, NULL);
    Symbol sym = env_resolve(&p->env, name);
    if(env_get_categoria(&p->env, sym) != SYM_tipo)
        return TIPO_INVAL;
    return env_get_tipo(&p->env, sym);
}

// Versão base da função parse_apenas_tipo com um parâmetro extra que permite
// saber o nível de aninhamento caso o tipo seja vetorial
static Tipo parse_apenas_tipo_ext(ParseState *p, Loc *loc, int *d,
        bool var_size) {
# define X(t) parse_advance_tok(p); return tipo_simples_new(t)
    *loc = p->current_tok.loc;
    switch(p->current_tok.tipo) {
    case TOK_tipo_inteiro: X(TIPO_inteiro);
    case TOK_tipo_real   : X(TIPO_real);
    case TOK_tipo_logico : X(TIPO_logico);
    case TOK_tipo_texto  : X(TIPO_texto);
    case TOK_tipo_carac  : X(TIPO_carac);

    case TOK_open_square: return vetorial(p, loc, d, var_size);
    case TOK_ident: return estrut(p, loc);
    case TOK_const: return estrut(p, loc);

    default:
        if(!p->panic) diag_unexpected_tok_msg(p->diags,
                p->current_tok, "um tipo");
        p->panic = true;
        return TIPO_INVAL;
    }
# undef X
}

Tipo parse_apenas_tipo(ParseState *p, Loc *loc) {
    int d = 0; // aninhamento inicial
    return parse_apenas_tipo_ext(p, loc, &d, false);
}

// Checa se um token pode ser o início de um tipo (sem :)
static bool begins_tipo(TipoToken tok) {
    switch(tok) {
    case TOK_tipo_inteiro:
    case TOK_tipo_real:
    case TOK_tipo_logico:
    case TOK_tipo_texto:
    case TOK_tipo_carac:
    case TOK_open_square:
    case TOK_ident:
    case TOK_const:
        return true;
    default:
        return false;
    }
}

Tipo parse_opt_tipo(ParseState *p, Loc *loc) {
    if(!begins_tipo(p->current_tok.tipo))
        return tipo_simples_new(TIPO_vazio);
    return parse_apenas_tipo(p, loc);
}

Tipo parse_tipo(ParseState *p, Loc *loc) {
    if(!parse_advance_if(p, TOK_colon))
        return TIPO_INVAL;
    return parse_apenas_tipo(p, loc);
}

Tipo parse_tipo_param(ParseState *p, Loc *loc, bool *is_ref) {
    if(!parse_advance_if(p, TOK_colon))
        return TIPO_INVAL;
    int d = 0;
    *is_ref = parse_advance_if(p, TOK_ampersand);
    return parse_apenas_tipo_ext(p, loc, &d, true);
}
