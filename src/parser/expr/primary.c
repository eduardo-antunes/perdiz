#include <assert.h>

#include "loc.h"
#include "string/view.h"
#include "utils.h"
#include "valor.h"
#include "tokens.h"
#include "parser.h"
#include "generic_vec.h"

#include "tipos.h"
#include "sym/core.h"
#include "sym/env.h"

#include "ast/expr.h"
#include "ast/core.h"

#include "diag/core.h"

// Processa um literal vetorial
static Expr *vetor_expr(ParseState *p, ExprData *data) {
    size_t n = 0;
    bool erro_tipo = false;
    Tipo interno = TIPO_INVAL;

    Loc open_square = p->current_tok.loc;
    data->loc = open_square; // localização inicial
    parse_advance_tok(p);    // consome '['

    data->is_const = false; // vetores não são constantes!
    GenericVec *elems = ast_vec_new(&p->ast);
    while(p->current_tok.tipo != TOK_close_square
            && p->current_tok.tipo != TOK_end) {
        // Cada item depois do primeiro deve ser precedido por uma vírgula
        if(n > 0) {
            if(p->current_tok.tipo != TOK_comma) {
                if(!p->panic) diag_unexpected_tok(p->diagnostics,
                        p->current_tok, TOK_comma);
                p->panic = true;
                return NULL;
            }
            parse_advance_tok(p); // consome ','
        }
        // Vírgula sobressalente aceita
        if(p->current_tok.tipo == TOK_close_square
                || p->current_tok.tipo == TOK_end) break;

        // Processamento da expressão de cada item
        ExprData val_dat;
        Expr *val = parse_expr(p, &val_dat);
        if(val == NULL) return NULL;
        generic_vec_push(elems, val);

        if(n == 0) {
            // O primeiro valor do vetor define qual tipo será esperado dos
            // demais itens. NOTA qualquer erro de tipagem é reportado e desliga
            // a verificação, para evitar cascatas
            interno = val_dat.tipo;
            if(tipo_inval(interno)) erro_tipo = true;
        } else {
            // Verificamos se o tipo bate com o do primeiro elemento. Note que,
            // novamente, qualquer erro desliga a verificação
            if(!erro_tipo && !tipo_inval(val_dat.tipo)
                    && !tipo_contains(interno, val_dat.tipo)) {
                erro_tipo = true;
                diag_unexpected_type(p->diagnostics, val_dat, interno);
            }
        }
        loc_extend(&data->loc, val_dat.loc);
        n += 1;
    }
    if(p->current_tok.tipo != TOK_close_square) {
        if(!p->panic) diag_message(p->diagnostics, open_square, SEV_error,
                "colchete aberto não foi fechado");
        p->panic = true;
        return NULL;
    }
    loc_extend(&data->loc, p->current_tok.loc);
    parse_advance_tok(p); // consome ']'

    // Finalmente, montamos a expressão final e seus dados associados. Se
    // ocorreu um erro de tipagem, o tipo é dado como invalido
    data->tipo = (interno.cat == CAT_simples)
        ? tipo_vs_new(interno.as.simples, n)
        : tipo_vetor_new(&p->tipos, interno, n);
    return expr_vetor_new(&p->ast, elems);
}

// Obtém e retorna o valor de uma constante como um nó de expressão
static Expr *const_expr(ParseState *p, ExprData *data) {
    SymbolId sym = env_resolve(&p->env, p->current_tok.as.texto);
    if(sym == NO_SYMBOL) return NULL;

    Valor val = env_get_const(&p->env, sym);
    if(val.tipo == VALOR_nulo) return NULL;

    data->is_const = true;
    data->loc = p->current_tok.loc;
    data->tipo = env_get_tipo(&p->env, sym);
    return valor_to_expr(&p->ast, val);
}

// Ponte entre lvalues (referências a espaços de memória) e expressões primárias
static Expr *ref_expr(ParseState *p, ExprData *data) {
    if(p->next_tok.tipo == TOK_open_paren) {
        return expr_call_new(&p->ast, parse_call(p, data));
    } else if(p->next_tok.tipo == TOK_open_square) {
        // Momento ambiguidade imprevista: como diferenciar entre um literal de
        // estrutura e um acesso a vetor? A resposta é checar se o identificador
        // é um tipo. Se for, temos um literal de estrutura
        StringView name = p->current_tok.as.texto;
        SymbolId sym = env_resolve(&p->env, name);
        if(sym != NO_SYMBOL && env_get_categoria(&p->env, sym) == SYM_tipo)
            return parse_estrutura_expr(p, data, sym);
    }

    // Propagação de constantes significa substituir o valor de constantes
    // previamente declaradas nos pontos onde elas são usadas como expressões.
    // Isso significa que tal substituição deve ocorrer aqui
    if(p->current_tok.tipo == TOK_const) {
        Expr *prop = const_expr(p, data);
        if(prop != NULL) {
            parse_advance_tok(p); // consome constante
            return prop;
        }
    }
    Lval *ref = parse_lval(p, data);
    if(ref == NULL) return NULL;
    return expr_ref_new(&p->ast, ref);
}

// Processa uma expressão entre parênteses
static Expr *paren_expr(ParseState *p, ExprData *data) {
    Loc open_paren = p->current_tok.loc;
    parse_advance_tok(p); // consome '('

    Expr *expr = parse_expr(p, data);
    if(expr == NULL) return NULL;
    if(p->current_tok.tipo != TOK_close_paren) {
        // Parênteses não balanceados...
        if(!p->panic) diag_message(p->diagnostics, open_paren, SEV_error,
                "parêntese aberto não foi fechado");
        p->panic = true;
        return NULL;
    }
    // Calculamos a localização da expressão final combinando as
    // localizações dos parênteses com a da expressão interna
    loc_extend(&open_paren, data->loc);
    loc_extend(&open_paren, p->current_tok.loc);
    parse_advance_tok(p); // consome ')'
    data->loc = open_paren;
    return expr;
}

// Inicializa os dados básicos de uma expressão
static void expr_data_init(ExprData *data, Loc loc) {
    data->tipo = TIPO_INVAL;
    data->is_const = true;
    data->loc = loc;
}

// -----------------------------------------------------------------------------

static Expr *primary(ParseState *p, ExprData *data) {
    Expr *expr;
    expr_data_init(data, p->current_tok.loc);
    switch(p->current_tok.tipo) {
        // Expressões primárias mais "sofisticadas"
        case TOK_ident      : return ref_expr   (p, data);
        case TOK_const      : return ref_expr   (p, data);
        case TOK_open_paren : return paren_expr (p, data);
        case TOK_open_square: return vetor_expr (p, data);

        // Literais simples são tratados aqui, diretamente
        case TOK_inteiro:
            data->tipo = tipo_simples_new(TIPO_inteiro);
            expr = expr_inteiro_new(&p->ast, p->current_tok.as.inteiro);
            break;
        case TOK_real:
            data->tipo = tipo_simples_new(TIPO_real);
            expr = expr_real_new(&p->ast, p->current_tok.as.real);
            break;
        case TOK_logico:
            data->tipo = tipo_simples_new(TIPO_logico);
            expr = expr_logico_new(&p->ast, p->current_tok.as.logico);
            break;
        case TOK_texto:
            data->is_const = false; // não é considerado constante
            data->tipo = tipo_simples_new(TIPO_texto);
            expr = expr_texto_new(&p->ast, p->current_tok.as.texto);
            break;
        case TOK_carac:
            data->tipo = tipo_simples_new(TIPO_carac);
            expr = expr_carac_new(&p->ast, p->current_tok.as.carac);
            break;
        default:
            // Caso de erro padrão
            if(!p->panic) diag_unexpected_tok_msg(p->diagnostics,
                    p->current_tok, "uma expressão");
            p->panic = true;
            return NULL;
    }
    parse_advance_tok(p);
    return expr;
}

Expr *parse_primary_expr(ParseState *p, ExprData *data) {
    Expr *e = primary(p, data);
    // Qualquer número de conversões de tipo é aceito aqui
    while(p->current_tok.tipo == TOK_right_arrow) {
        loc_extend(&data->loc, p->current_tok.loc);
        parse_advance_tok(p); // consome '->'

        TipoData tipo_dat;
        Tipo tipo = parse_tipo_nocolon(p, &tipo_dat);
        switch(tipo_dat.anota) {
            case ANOTA_ausente:
                if(!p->panic) diag_unexpected_tok_msg(p->diagnostics,
                        p->current_tok, "um tipo");
                p->panic = true;
                return NULL;
            case ANOTA_parcial:
                diag_message(p->diagnostics, tipo_dat.loc, SEV_error,
                        "impossível converter para um tipo parcial");
                tipo = TIPO_INVAL;
                break;
            case ANOTA_completa:
                break; // tudo ok
        }
        loc_extend(&data->loc, tipo_dat.loc);
        if(!tipo_valid_conv(tipo, data->tipo)) {
            diag_invalid_type_conv(p->diagnostics, data->loc,
                    tipo, data->tipo);
            // Não é constante porque não deu certo
            data->is_const = false;
        }
        else data->tipo = tipo; // conversão deu certo!
        // Será constante se a expressão sendo convertida o for, a não ser que
        // o tipo ao qual seja seja convertida não seja constante
        if(!tipo_const(tipo)) data->is_const = false;
        e = expr_tipo_conv_new(&p->ast, e, tipo);
    }
    return e;
}
