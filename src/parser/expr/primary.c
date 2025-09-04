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

#include "diag.h"
#include "sym.h"
#include "sym/env.h"
#include "tipos.h"
#include "parser.h"

#include "ast/expr.h"
#include "ast/lval.h"
#include "def/tokens.h"
#include "string/view.h"

// Propaga o valor de uma constante como uma expressão
static Expr *const_expr(ParseState *p, ExprData *data, StringView name) {
    Symbol sym = env_resolve(&p->env, name);
    Valor val = env_get_const(&p->env, sym);
    if(val.tipo == VALOR_nulo) return NULL;

    data->is_const = true;
    data->loc = p->current_tok.loc;
    data->tipo = env_get_tipo(&p->env, sym);
    return valor_to_expr(&p->ast, val);
}

Expr *parse_primary_expr_with(ParseState *p, ExprData *data, StringView name) {
    Call call;
    Symbol sym;
    Lval *lval = NULL;
    switch(p->current_tok.tipo) {
    case TOK_open_paren:
        call = parse_func(p, data, name);
        return expr_func_new(&p->ast, call, data->tipo);
    case TOK_dot:
    case TOK_open_square:
        lval = parse_lval_with(p, data, name);
        return expr_lval_new(&p->ast, lval, data->tipo);
    case TOK_open_curly:
        // A expressão só é interpretada como uma estrutura quando o
        // identificador refere-se a um tipo de estrutura
        if((sym = env_resolve(&p->env, name)) != NO_SYMBOL
                && env_get_categoria(&p->env, sym) == SYM_tipo)
            return parse_estrut(p, data, sym);
        // fallthrough
    default:
        // Propagação de constantes significa substituir o valor de constantes
        // previamente declaradas nos pontos onde elas são usadas como expressões.
        // Isso significa que tal substituição deve ocorrer aqui
        if(data->is_const) {
            Expr *prop = const_expr(p, data, name);
            if(prop != NULL) return prop;
        }
        lval = parse_lval_with(p, data, name);
        return expr_lval_new(&p->ast, lval, data->tipo);
    }
}

// Expressão iniciada por um identificador
// Pode ser um lvalue, uma chamada de função ou literal de estrutura
static Expr *ident_expr(ParseState *p, ExprData *data) {
    StringView name = parse_id(p, &data->is_const);
    if(name.text == NULL) return NULL;
    return parse_primary_expr_with(p, data, name);
}

// Processa uma expressão entre parênteses
static Expr *paren_expr(ParseState *p, ExprData *data) {
    return parse_delims(p,
            TOK_open_paren, TOK_close_paren,
            (ParseFn)parse_expr, data, &data->loc,
            "parêntese aberto não fechado");
}

// -----------------------------------------------------------------------------

// Inicializa os dados básicos de uma expressão
static void expr_data_init(ExprData *data, Loc loc) {
    data->tipo = TIPO_INVAL;
    data->is_const = true;
    data->loc = loc;
}

static Expr *primary(ParseState *p, ExprData *data) {
    Expr *expr;
    expr_data_init(data, p->current_tok.loc);
    switch(p->current_tok.tipo) {
    // Expressões primárias mais "sofisticadas"
    case TOK_ident      : return ident_expr (p, data);
    case TOK_const      : return ident_expr (p, data);
    case TOK_open_paren : return paren_expr (p, data);
    case TOK_open_square: return parse_vetor(p, data);

    // Literais simples são tratados aqui, diretamente
    case TOK_inteiro:
        data->tipo = tipo_simples_new(TIPO_inteiro);
        expr = expr_inteiro_new(&p->ast, p->scan.val.inteiro);
        break;
    case TOK_real:
        data->tipo = tipo_simples_new(TIPO_real);
        expr = expr_real_new(&p->ast, p->scan.val.real);
        break;
    case TOK_logico:
        data->tipo = tipo_simples_new(TIPO_logico);
        expr = expr_logico_new(&p->ast, p->scan.val.logico);
        break;
    case TOK_texto:
        data->is_const = false; // não é considerado constante
        data->tipo = tipo_simples_new(TIPO_texto);
        expr = expr_texto_new(&p->ast, p->scan.val.texto);
        break;
    case TOK_carac:
        data->tipo = tipo_simples_new(TIPO_carac);
        expr = expr_carac_new(&p->ast, p->scan.val.carac);
        break;
    default:
        // Caso de erro padrão
        if(!p->panic) diag_unexpected_tok_msg(p->diags,
                p->current_tok, "uma expressão");
        p->panic = true;
        return NULL;
    }
    parse_advance_tok(p);
    return expr;
}

// -----------------------------------------------------------------------------

// NOTA: apesar do nome, está mais envolvida com o processamento de conversões
// de tipo, cuja precedência é precisamente logo acima de uma expressão
// primária. Isso as torna muito convenientes de serem tratadas aqui
Expr *parse_primary_expr(ParseState *p, ExprData *data) {
    Expr *e = primary(p, data);
    // Qualquer número de conversões de tipo é aceito aqui
    while(p->current_tok.tipo == TOK_right_arrow) {
        loc_extend(&data->loc, p->current_tok.loc);
        parse_advance_tok(p); // consome '->'

        Loc tipo_loc;
        Tipo tipo = parse_apenas_tipo(p, &tipo_loc);
        if(tipo_inval(tipo)) return NULL;

        loc_extend(&data->loc, tipo_loc);
        if(!tipo_valid_conv(tipo, data->tipo)) {
            diag_invalid_type_conv(p->diags, data->loc,
                    tipo, data->tipo);
            // Não é constante porque não deu certo
            data->is_const = false;
        } else data->tipo = tipo; // conversão deu certo!
        // Será constante se a expressão sendo convertida o for, a não ser que
        // o tipo ao qual seja seja convertida não possa ser constante
        if(!tipo_const(tipo)) data->is_const = false;
        e = expr_tipo_conv_new(&p->ast, e, tipo);
    }
    return e;
}
