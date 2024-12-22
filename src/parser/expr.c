#include <assert.h>

#include "ast/expr/arena.h"
#include "loc.h"
#include "tokens.h"
#include "scanner.h"
#include "parser.h"

#include "ast/expr/extra.h"
#include "ast/expr/init_utils.h"

#include "diagnostics/core.h"
#include "diagnostics/init_utils.h"

#include "symbols/core.h"
#include "symbols/env.h"

#include "tipos/arena.h"
#include "tipos/core.h"

static TipoSimples log[] = { TIPO_logico };
static TipoSimples num[] = { TIPO_inteiro, TIPO_real };

#define EXPECTED_LOG log, 1
#define EXPECTED_NUM num, 2

// Inicializa os metadados de uma expressão
static void expr_data_init(ExprData *data, Loc loc) {
    data->tipo = NO_TIPO;
    data->is_const = true;
    data->loc = loc;
}

Expr *sym_expr(ParseState *p, ExprData *data) {
    if(p->current_tok.tipo == TOK_ident) data->is_const = false;
    SymbolId sym = env_resolve(&p->env, p->scan.last_texto);
    if(sym == NO_SYMBOL) {
        // Referência a um símbolo indefinido
        diag_undefined_ref(p->diagnostics, p->current_tok.loc,
                p->scan.last_texto, data->is_const);
    } else data->tipo = env_get_tipo(&p->env, sym);

    parse_advance_tok(p); // consome o token do símbolo
    return expr_sym_new(&p->expr_ar, sym);
}

// Processa um literal vetorial
static Expr *vetor_expr(ParseState *p, ExprData *data) {
    Loc open_square = p->current_tok.loc, loc = open_square;
    parse_advance_tok(p); // consome '['
    Tipo t = NO_TIPO;
    Expr **items = NULL;
    size_t num_items = 0;
    while(p->current_tok.tipo != TOK_close_square
            && p->current_tok.tipo != TOK_end) {
        // Cada item depois do primeiro deve ser precedido por uma vírgula
        if(num_items > 0) {
            if(p->current_tok.tipo != TOK_comma) {
                p->panic = true;
                static const TipoToken comma[] = { TOK_comma };
                diag_unexpected_tok(p->diagnostics, p->current_tok, comma, 1);
                return NULL;
            }
            parse_advance_tok(p); // consome ','
        }

        ExprData val_dat;
        Expr *val = parse_expr(p, &val_dat);
        if(val == NULL) return NULL;
        // Adicionamos a expressão ao vetor de ponteiros da expressão vetorial
        Expr **pos = expr_arena_get_new_ptr(&p->expr_ar);
        *pos = val;
        if(num_items == 0) {
            // Esse é o primeiro valor do vetor. A partir dele criam-se as
            // expectativas apropriadas em relação a seu tipo, por exemplo
            t = val_dat.tipo;
            // Essa linha baseia-se na suposição de que os ponteiros são
            // alocados na arena sequencialmente. Importante conservar essa
            // propriedade ou esse código vai deixar de funcionar
            items = pos;
        } else {
            // O tipo deve ser testado em relação ao que já foi visto antes,
            // pois vetores devem ser estritamente homogêneos
            if(!tipo_eq(t, val_dat.tipo)) {
                diag_unexpected_type2(p->diagnostics, val_dat.loc,
                        val_dat.tipo, t);
            }
        }
        if(!val_dat.is_const) data->is_const = false;
        add_locations(&loc, val_dat.loc);
        num_items += 1;
    }
    if(p->current_tok.tipo != TOK_close_square) {
        p->panic = true;
        diag_message(p->diagnostics, open_square, SEV_error,
                "colchete aberto não foi fechado");
        return NULL;
    }
    add_locations(&loc, p->current_tok.loc);
    parse_advance_tok(p); // consome ']'

    // Finalmente, montamos a expressão final e seus dados associados
    data->loc = loc;
    data->tipo = tipo_vetor_get(&p->tipo_ar, t, num_items);
    return expr_vetor_new(&p->expr_ar, items, num_items);
}

// Processa uma expressão primária
static Expr *primary_expr(ParseState *p, ExprData *data) {
    Loc open_delim;
    expr_data_init(data, p->current_tok.loc);

    Expr *expr = NULL;
    switch(p->current_tok.tipo) {
        // Literais simples
        case TOK_inteiro:
            data->tipo = tipo_simples_get(TIPO_inteiro);
            expr = expr_inteiro_new(&p->expr_ar, p->scan.last_integral);
            parse_advance_tok(p); // consome inteiro
            break;
        case TOK_real:
            data->tipo = tipo_simples_get(TIPO_real);
            expr = expr_real_new(&p->expr_ar, p->scan.last_real);
            parse_advance_tok(p); // consome real
            break;
        case TOK_logico:
            data->tipo = tipo_simples_get(TIPO_logico);
            expr = expr_logico_new(&p->expr_ar, p->scan.last_integral != 0);
            parse_advance_tok(p); // consome lógico
            break;
        case TOK_texto:
            data->tipo = tipo_simples_get(TIPO_texto);
            expr = expr_texto_new(&p->expr_ar, p->scan.last_texto);
            parse_advance_tok(p); // consome texto
            break;

        // Acesso a uma variável ou constante
        case TOK_ident:
        case TOK_const:
            expr = sym_expr(p, data);
            break;

        // Expressão entre parênteses (alta precedência)
        case TOK_open_paren:
            open_delim = p->current_tok.loc;
            parse_advance_tok(p); // consome '('
            expr = parse_expr(p, data);
            if(expr == NULL) return NULL;
            if(p->current_tok.tipo != TOK_close_paren) {
                // Parênteses não balanceados...
                p->panic = true;
                diag_message(p->diagnostics, open_delim, SEV_error,
                        "parêntese aberto não foi fechado");
                return NULL;
            }
            parse_advance_tok(p); // consome ')'
            // Calculamos a localização da expressão final combinando as
            // localizações dos parênteses com a da expressão interna
            add_locations(&open_delim, data->loc);
            add_locations(&open_delim, p->current_tok.loc);
            data->loc = open_delim;
            break;

        // Literal vetorial
        case TOK_open_square:
            expr = vetor_expr(p, data);
            if(expr == NULL) return NULL;
            break;

        default:
            // Erro: token inesperado...
            p->panic = true;
            diag_unexpected_tok_msg(p->diagnostics, p->current_tok,
                    "um valor ou expressão entre parênteses");
            return NULL;
    }
    assert(expr != NULL && "[?] Valor de expressão não foi inicializado");
    return expr;
}

static Expr *unary_expr(ParseState *p, ExprData *data) {
    UnOp op;
    ExprData rhs_dat;
    switch(p->current_tok.tipo) {
        case TOK_plus:  op = UNOP_mais;    break;
        case TOK_minus: op = UNOP_menos;   break;
        case TOK_neg:   op = UNOP_negacao; break;
        default:
            return primary_expr(p, data); // não é expressão unária
    }
    data->loc = p->current_tok.loc;
    parse_advance_tok(p); // consome operador unário
    // Expressão unária interna (associatividade pela direita)
    Expr *rhs = unary_expr(p, &rhs_dat);
    if(rhs == NULL) return NULL;

    // Verificação estática de tipo! NOTA: a presença de um tipo inválido
    // "desliga" a verificação de tipos e propaga-se pela árvore de tipos
    bool err = false;
    if(!tipo_simples_eq(rhs_dat.tipo, TIPO_invalido))
        switch(op) {
            case UNOP_mais:
            case UNOP_menos:
                if(!tipo_simples_num(rhs_dat.tipo)) {
                    err = true;
                    diag_unexpected_type(p->diagnostics, rhs_dat.loc,
                            rhs_dat.tipo, EXPECTED_NUM);
                } else data->tipo = rhs_dat.tipo;
                break;
            case UNOP_negacao:
                if(!tipo_simples_eq(rhs_dat.tipo, TIPO_logico)) {
                    err = true;
                    diag_unexpected_type(p->diagnostics, rhs_dat.loc,
                            rhs_dat.tipo, EXPECTED_LOG);
                } else data->tipo = rhs_dat.tipo;
                break;
            default:
                assert(0);
        }
    else err = true;
    if(err) data->tipo = NO_TIPO;

    add_locations(&data->loc, rhs_dat.loc);
    return expr_unaria_new(&p->expr_ar, op, rhs);
}

Expr *parse_expr(ParseState *p, ExprData *data) {
    return unary_expr(p, data);
}

#undef EXPECTED_NUM
#undef EXPECTED_LOG
