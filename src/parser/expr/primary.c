#include <assert.h>

#include "loc.h"
#include "tokens.h"
#include "parser.h"

#include "ast/expr/arena.h"
#include "ast/expr/init_utils.h"

#include "diagnostics/core.h"
#include "diagnostics/init_utils.h"

#include "tipos/arena.h"
#include "tipos/core.h"

#include "utils/vec.h"
#include "utils/vec_arena.h"

// Processa um literal vetorial
static Expr *vetor_expr(ParseState *p, ExprData *data) {
    size_t n = 0;
    bool erro_tipo = false;
    Tipo interno = TIPO_INVAL;

    Loc open_square = p->current_tok.loc;
    data->loc = open_square; // localização inicial
    parse_advance_tok(p);    // consome '['

    data->is_const = true;
    GenericVec *elems = vec_arena_new(&p->vecs);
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
                diag_unexpected_type(p->diagnostics, val_dat.loc,
                        val_dat.tipo, interno);
            }
        }
        if(!val_dat.is_const) data->is_const = false;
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
    data->tipo = tipo_vetor_new(&p->tipos, interno, n);
    return expr_vetor_new(&p->exprs, elems);
}

// Ponte entre lvalues (referências a espaços de memória) e expressões primárias
static Expr *reference(ParseState *p, ExprData *data) {
    Lval *ref = parse_ref(p, data);
    return ref != NULL ? expr_ref_new(&p->exprs, ref) : NULL;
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
    data->is_const= true;
    data->loc = loc;
}

// -----------------------------------------------------------------------------

Expr *parse_primary_expr(ParseState *p, ExprData *data) {
    expr_data_init(data, p->current_tok.loc);
    switch(p->current_tok.tipo) {
        // Expressões primárias mais "sofisticadas"
        case TOK_ident      : return reference  (p, data);
        case TOK_const      : return reference  (p, data);
        case TOK_open_paren : return paren_expr (p, data);
        case TOK_open_square: return vetor_expr (p, data);

        // Literais simples são tratados aqui, diretamente
        case TOK_inteiro:
            data->tipo = mk_tipo(TIPO_inteiro);
            parse_advance_tok(p);
            return expr_inteiro_new(&p->exprs, p->scan.last_integral);
        case TOK_real:
            data->tipo = mk_tipo(TIPO_real);
            parse_advance_tok(p);
            return expr_real_new(&p->exprs, p->scan.last_real);
        case TOK_logico:
            data->tipo = mk_tipo(TIPO_logico);
            parse_advance_tok(p);
            return expr_logico_new(&p->exprs, p->scan.last_integral != 0);
        case TOK_texto:
            data->tipo = mk_tipo(TIPO_texto);
            parse_advance_tok(p);
            return expr_texto_new(&p->exprs, p->scan.last_texto);
        // Caso de erro padrão
        default:
            if(!p->panic) diag_unexpected_tok_msg(p->diagnostics,
                    p->current_tok, "uma expressão");
            p->panic = true;
            return NULL;
    }
}
