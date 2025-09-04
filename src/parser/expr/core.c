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

#include <assert.h>

#include "diag.h"
#include "tipos.h"
#include "parser.h"
#include "ast/expr.h"

#include "def/loc.h"
#include "def/attr.h"
#include "def/tokens.h"
#include "def/operators.h"

static void check_num(DiagVec *diags, const ExprData *data, bool *ok) {
    if(tipo_num(data->tipo)) return;
    diag_unexpected_type_num(diags, *data);
    *ok = false;
}

static void check_s(DiagVec *diags, const ExprData *data,
        bool *ok, TipoSimples t) {
    if(tipo_contains_s(t, data->tipo)) return;
    diag_unexpected_type_sim(diags, *data, t);
    *ok = false;
}

// Usado especificamente na verificação de operadores de igualdade
static void check_not_vec(DiagVec *diags, const ExprData *data,
        bool *ok) {
    if(!tipo_vetor(data->tipo)) return;
    diag_unexpected_type_msg(diags, *data, "um valor de tipo primitivo");
    *ok = false;
}

// -----------------------------------------------------------------------------

// Processa expressões unárias
static Expr *unary_expr(ParseState *p, ExprData *data) {
    UnOp op;
    ExprData rhs_dat;
    switch(p->current_tok.tipo) {
    case TOK_plus:  op = UNOP_mais;    break;
    case TOK_minus: op = UNOP_menos;   break;
    case TOK_neg:   op = UNOP_negacao; break;
    default: return parse_primary_expr(p, data);
    }
    data->loc = p->current_tok.loc;
    parse_advance_tok(p); // consome operador unário
    // Expressão unária interna (associatividade pela direita)
    Expr *rhs = unary_expr(p, &rhs_dat);
    if(rhs == NULL) return NULL;

    // Verificação de tipos aqui é bem simples e baseia-se nas classes de
    // operação. Apenas operadores numéricos e lógicos são reconhecidos
    bool ok = true;
    switch(unop_class[op]) {
    case OP_num:
        check_num(p->diags, &rhs_dat, &ok);
        break;
    case OP_logico:
        check_s(p->diags, &rhs_dat, &ok, TIPO_logico);
        break;
    default: assert(0);
    }
    data->is_const = rhs_dat.is_const;
    data->tipo = ok ? rhs_dat.tipo : TIPO_INVAL;
    loc_extend(&data->loc, rhs_dat.loc);
    return expr_unaria_new(&p->ast, op, rhs, data->tipo.as.simples);
}

// -----------------------------------------------------------------------------

// Tabela de precedência de operadores binários. Quanto maior o número, maior
// o nível de precedência; isso é levado em consideração no algoritmo
static const int precedence_values[] = {
    [ BINOP_disj       ] = 0,
    [ BINOP_conj       ] = 1,
    [ BINOP_eq         ] = 2,
    [ BINOP_ne         ] = 2,
    [ BINOP_less       ] = 3,
    [ BINOP_less_eq    ] = 3,
    [ BINOP_greater    ] = 3,
    [ BINOP_greater_eq ] = 3,
    [ BINOP_sum        ] = 4,
    [ BINOP_sub        ] = 4,
    [ BINOP_mul        ] = 5,
    [ BINOP_div        ] = 5,
    [ BINOP_idiv       ] = 5,
    [ BINOP_mod        ] = 5,
};

// Reconhece tokens de operadores binários, retornando -1 caso não o tipo de
// token dado não corresponda a nenhum tipo de operador
static BinOp binop_from_token(TipoToken tok) {
# define R(tok, binop) case tok: return binop;
    switch(tok) {
    R( TOK_plus       , BINOP_sum        )
    R( TOK_minus      , BINOP_sub        )
    R( TOK_star       , BINOP_mul        )
    R( TOK_slash      , BINOP_div        )
    R( TOK_dslash     , BINOP_idiv       )
    R( TOK_percent    , BINOP_mod        )
    R( TOK_less       , BINOP_less       )
    R( TOK_less_eq    , BINOP_less_eq    )
    R( TOK_greater    , BINOP_greater    )
    R( TOK_greater_eq , BINOP_greater_eq )
    R( TOK_equal_eq   , BINOP_eq         )
    R( TOK_bang_eq    , BINOP_ne         )
    R( TOK_disj       , BINOP_disj       )
    R( TOK_conj       , BINOP_conj       )
    default: return (BinOp) -1;
    }
# undef R
}

// Verifica os tipos dos operandos de uma operação binária de uma categoria em
// particular. Retorna o tipo do resultado. Caso hajam erros, retorna um tipo
// inválido e reporta-os
static Tipo merge_types(const ExprData *lhs, OperatorClass op,
        const ExprData *rhs, DiagVec *diagnostics) {
    bool ok = true;
    switch(op) {
    case OP_num:
    case OP_relacional:
    case OP_num_real:
    case OP_num_inteiro:
        check_num(diagnostics, lhs, &ok);
        check_num(diagnostics, rhs, &ok);
        break;
    case OP_inteiro:
        check_s(diagnostics, lhs, &ok, TIPO_inteiro);
        check_s(diagnostics, rhs, &ok, TIPO_inteiro);
        break;
    case OP_logico:
        check_s(diagnostics, lhs, &ok, TIPO_logico);
        check_s(diagnostics, rhs, &ok, TIPO_logico);
        break;
    case OP_eq:
        // Operadores de igualdade não funcionam com vetores e esperam
        // operandos com tipos devidamente compatíveis entre si
        check_not_vec(diagnostics, lhs, &ok);
        check_not_vec(diagnostics, rhs, &ok);
        if(ok && !tipo_contains(lhs->tipo, rhs->tipo)
                && !tipo_contains(rhs->tipo, lhs->tipo)) {
            diag_unexpected_type(diagnostics, *rhs, lhs->tipo);
            ok = false;
        }
    }
    if(!ok) return TIPO_INVAL;
    Tipo t = { .cat = CAT_simples };
    switch(op) {
    case OP_num:
        // Aqui, sabemos pelas verificações anteriores que ambos os tipos
        // envolvidos são simples e numéricos
        t.as.simples = (lhs->tipo.as.simples == TIPO_real
                || rhs->tipo.as.simples == TIPO_real) ?
            TIPO_real : TIPO_inteiro;
        break;
    case OP_inteiro:
        t.as.simples = TIPO_inteiro;
        break;
    case OP_relacional:
    case OP_logico:
    case OP_eq:
        t.as.simples = TIPO_logico;
        break;
    case OP_num_real : t.as.simples = TIPO_real; break;
    case OP_num_inteiro: t.as.simples = TIPO_inteiro; break;
    }
    return t;
}

// Processa o lado direito de uma expressão binária, considerando a tabela de
// precedência de operadores. Algoritmo: precedence parsing
static Expr *binary_rhs(ParseState *p, Expr *lhs, ExprData *lhs_dat,
        int min_precedence) {
    // Série de pares (O, E), onde O é um operador binário e E é uma expressão
    // unária. Consome apenas aqueles pares cujo operador esteja acima do nível
    // mínimo fornecido (parâmetro prec)
    Loc loc = lhs_dat->loc;
    while(1) {
        BinOp op = binop_from_token(p->current_tok.tipo);
        int precedence = (op >= 0) ? precedence_values[op] : -1;
        if(precedence < min_precedence) return lhs; // encerramos
        loc_extend(&loc, p->current_tok.loc);
        parse_advance_tok(p); // consume operador
        // Processamos a expressão unária que segue
        ExprData rhs_dat;
        Expr *rhs = unary_expr(p, &rhs_dat);
        if(rhs == NULL) return NULL;

        // Devemos agora observar a precedência do próximo operador para
        // determinar onde a expressão que acabamos de processar se encaixa
        BinOp next_op = binop_from_token(p->current_tok.tipo);
        int next_prec = (next_op >= 0) ? precedence_values[next_op] : -1;
        if(precedence < next_prec) {
            rhs = binary_rhs(p, rhs, &rhs_dat, precedence + 1);
            if(rhs == NULL) return NULL;
        }
        // Verificação estática de tipos e finalização
        lhs_dat->tipo = merge_types(lhs_dat, binop_class[op], &rhs_dat,
                p->diags);
        lhs_dat->is_const = (lhs_dat->is_const && rhs_dat.is_const);
        lhs = expr_binaria_new(&p->ast, lhs, op, rhs, lhs_dat->tipo.as.simples);
        loc_extend(&loc, rhs_dat.loc);
        loc_extend(&lhs_dat->loc, loc);
    }
}

// Processa expressões binárias
static Expr *binary_expr(ParseState *p, ExprData *data) {
    Expr *lhs = unary_expr(p, data);
    if(lhs == NULL) return NULL;
    // Começamos o processamento do lado direito considerando o nível de
    // precedência mais baixo possível
    return binary_rhs(p, lhs, data, 0);
}

// -----------------------------------------------------------------------------

Expr *parse_expr(ParseState *p, ExprData *data) {
    return binary_expr(p, data);
}

Expr *parse_expr_with(ParseState *p, ExprData *data, StringView name) {
    Expr *lhs = parse_primary_expr_with(p, data, name);
    if(lhs == NULL) return NULL;
    return binary_rhs(p, lhs, data, 0);
}

// Checa se um token pode iniciar uma expressão
static bool begins_expr(TipoToken tok) {
    switch(tok) {
    case TOK_open_paren:
    case TOK_open_square:
    case TOK_inteiro:
    case TOK_real:
    case TOK_logico:
    case TOK_texto:
    case TOK_carac:
    case TOK_ident:
    case TOK_const:
    case TOK_plus:
    case TOK_minus:
    case TOK_neg:
        return true;
    default:
        return false;
    }
}

Expr *parse_optexpr(ParseState *p, ExprData *data) {
    if(!begins_expr(p->current_tok.tipo))
        return NULL;
    return parse_expr(p, data);
}
