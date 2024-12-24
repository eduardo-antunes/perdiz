#include <assert.h>

#include "loc.h"
#include "tokens.h"
#include "scanner.h"
#include "parser.h"

#include "ast/expr/arena.h"
#include "ast/expr/extra.h"
#include "ast/expr/operators.h"
#include "ast/expr/init_utils.h"

#include "diagnostics/core.h"
#include "diagnostics/init_utils.h"

#include "symbols/core.h"
#include "symbols/env.h"

#include "tipos/arena.h"
#include "tipos/core.h"

// Expressões primárias --------------------------------------------------------

// Inicializa os metadados de uma expressão
static void expr_data_init(ExprData *data, Loc loc) {
    data->tipo = TIPO_NULO;
    data->is_const = true;
    data->loc = loc;
}

Expr *sym_expr(ParseState *p, ExprData *data) {
    switch(p->current_tok.tipo) {
        case TOK_ident: data->is_const = false; break;
        case TOK_const: data->is_const = true; break;
        default:
            if(!p->panic) diag_unexpected_tok_msg(p->diagnostics, p->current_tok,
                    "uma variável ou constante");
            p->panic = true;
            return NULL;
    }
    SymbolId sym = env_resolve(&p->env, p->scan.last_texto);
    if(sym == NO_SYMBOL) {
        // Referência a um símbolo indefinido
        diag_undefined_ref(p->diagnostics, p->current_tok.loc,
                p->scan.last_texto, data->is_const);
    } else data->tipo = env_get_tipo(&p->env, sym);

    data->loc = p->current_tok.loc;
    parse_advance_tok(p); // consome o token do símbolo
    return expr_sym_new(&p->expr_ar, sym);
}

// Processa um literal vetorial
static Expr *vetor_expr(ParseState *p, ExprData *data) {
    bool erro_tipo = false;   // ocorreu um erro de tipagem?
    Tipo interno = TIPO_NULO; // tipo dos itens
    Expr **items = NULL;      // ponteiro para o ínicio do vetor de expressões
    size_t num_items = 0;     // número de items processados

    Loc open_square = p->current_tok.loc;
    data->loc = open_square; // localização inicial
    parse_advance_tok(p);    // consome '['

    while(p->current_tok.tipo != TOK_close_square
            && p->current_tok.tipo != TOK_end) {
        // Cada item depois do primeiro deve ser precedido por uma vírgula
        if(num_items > 0) {
            if(p->current_tok.tipo != TOK_comma) {
                static const TipoToken comma[] = { TOK_comma };
                if(!p->panic) diag_unexpected_tok(p->diagnostics, p->current_tok,
                        comma, 1);
                p->panic = true;
                return NULL;
            }
            parse_advance_tok(p); // consome ','
        }
        // Processamento da expressão de cada item
        ExprData val_dat;
        Expr *val = parse_expr(p, &val_dat);
        if(val == NULL) return NULL;
        // Adicionamos a expressão ao vetor de ponteiros da expressão vetorial
        Expr **new_item = expr_arena_get_new_ptr(&p->expr_ar);
        *new_item = val;
        if(num_items == 0) {
            // O primeiro valor do vetor define qual tipo será esperado dos
            // demais itens. NOTA qualquer erro de tipagem é reportado e desliga
            // a verificação, para evitar cascatas
            interno = val_dat.tipo;
            if(tipo_invalido(interno)) erro_tipo = true;

            // Supõe-se aqui que os ponteiros serão alocados sequencialmente
            // na arena. Essa invariante deve ser mantida nessa estrutura
            items = new_item;
        } else {
            // Verificamos se o tipo bate com o do primeiro elemento. Note que,
            // novamente, qualquer erro desliga a verificação
            if(!erro_tipo && !tipo_invalido(val_dat.tipo)
                    && !tipo_eq(val_dat.tipo, interno)) {
                erro_tipo = true;
                diag_unexpected_type2(p->diagnostics, val_dat.loc,
                        val_dat.tipo, interno);
            }
        }
        if(!val_dat.is_const) data->is_const = false;
        loc_extend(&data->loc, val_dat.loc);
        num_items += 1;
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
    data->tipo = tipo_vetor_get(&p->tipo_ar, interno, num_items);
    return expr_vetor_new(&p->expr_ar, items, num_items);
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

// Processa uma expressão primária
static Expr *primary_expr(ParseState *p, ExprData *data) {
    Expr *expr = NULL;
    expr_data_init(data, p->current_tok.loc);

    switch(p->current_tok.tipo) {
        // Os tipos mais sofisticados de expressões primárias tem suas próprias
        // funções de processamento dedicadas
        case TOK_ident: return sym_expr(p, data);
        case TOK_const: return sym_expr(p, data);
        case TOK_open_paren: return paren_expr(p, data);
        case TOK_open_square: return vetor_expr(p, data);

        // Literais simples e erros são tratados aqui mesmo
        case TOK_inteiro:
            data->tipo = tipo_simples_get(TIPO_inteiro);
            expr = expr_inteiro_new(&p->expr_ar, p->scan.last_integral);
            break;
        case TOK_real:
            data->tipo = tipo_simples_get(TIPO_real);
            expr = expr_real_new(&p->expr_ar, p->scan.last_real);
            break;
        case TOK_logico:
            data->tipo = tipo_simples_get(TIPO_logico);
            expr = expr_logico_new(&p->expr_ar, p->scan.last_integral != 0);
            break;
        case TOK_texto:
            data->tipo = tipo_simples_get(TIPO_texto);
            expr = expr_texto_new(&p->expr_ar, p->scan.last_texto);
            break;
        default:
            if(!p->panic) diag_unexpected_tok_msg(p->diagnostics,
                    p->current_tok, "um valor ou expressão entre parênteses");
            p->panic = true;
            return NULL;
    }
    assert(expr != NULL);
    parse_advance_tok(p); // consome token do literal
    return expr;
}

// Expressões compostas --------------------------------------------------------

// Checa se um operando individual é numérico
static void check_num(DiagnosticVec *diags, const ExprData *data, bool *ok) {
    static TipoSimples numerico[] = { TIPO_inteiro, TIPO_real };
    if(!tipo_num(data->tipo)) {
        diag_unexpected_type(diags, data->loc, data->tipo, numerico, 2);
        *ok = false;
    }
}

// Checa se um operando individual é lógico
static void check_log(DiagnosticVec *diags, const ExprData *data, bool *ok) {
    static TipoSimples logico[] = { TIPO_logico };
    if(!tipo_simples_eq(data->tipo, TIPO_logico)) {
        diag_unexpected_type(diags, data->loc, data->tipo, logico, 1);
        *ok = false;
    }
}

// Processa expressões unárias
static Expr *unary_expr(ParseState *p, ExprData *data) {
    UnOp op;
    ExprData rhs_dat;
    switch(p->current_tok.tipo) {
        case TOK_plus:  op = UNOP_mais;    break;
        case TOK_minus: op = UNOP_menos;   break;
        case TOK_neg:   op = UNOP_negacao; break;
        default: return primary_expr(p, data); // expressão primária simples
    }
    data->loc = p->current_tok.loc;
    parse_advance_tok(p); // consome operador unário
    // Expressão unária interna (associatividade pela direita)
    Expr *rhs = unary_expr(p, &rhs_dat);
    if(rhs == NULL) return NULL;

    // Verificação estática de tipo! NOTA a presença de um tipo inválido
    // "desliga" a verificação de tipos e propaga-se pela árvore de tipos
    bool erro_tipo = false;
    if(!tipo_invalido(rhs_dat.tipo))
        switch(op) {
            case UNOP_mais:
            case UNOP_menos:
                check_num(p->diagnostics, &rhs_dat, &erro_tipo);
                break;
            case UNOP_negacao:
                check_log(p->diagnostics, &rhs_dat, &erro_tipo);
                break;
            default:
                assert(0); // não deveria acontecer
        }
    if(erro_tipo) data->tipo = TIPO_NULO;
    else data->tipo = rhs_dat.tipo;

    loc_extend(&data->loc, rhs_dat.loc);
    return expr_unaria_new(&p->expr_ar, op, rhs);
}

// Tabela de precedência de operadores binários. Quanto maior o número, maior
// o nível de precedência; isso é levado em consideração no algoritmo
static const int precedence_table[] = {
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
};

// Mapeia tokens em operadores binários, retornando -1 caso não exista
// um operador correspondente
static BinOp parse_binop(TipoToken tok) {
    switch(tok) {
        case TOK_plus:       return BINOP_sum;
        case TOK_minus:      return BINOP_sub;
        case TOK_star:       return BINOP_mul;
        case TOK_slash:      return BINOP_div;
        case TOK_dslash:     return BINOP_idiv;
        case TOK_less:       return BINOP_less;
        case TOK_less_eq:    return BINOP_less_eq;
        case TOK_greater:    return BINOP_greater;
        case TOK_greater_eq: return BINOP_greater_eq;
        case TOK_equal_eq:   return BINOP_eq;
        case TOK_bang_eq:    return BINOP_ne;
        case TOK_disj:       return BINOP_disj;
        case TOK_conj:       return BINOP_conj;
        default: return (BinOp) -1;
    }
}

// Verifica os tipos dos operandos de um operador binário, preenchendo os dados
// referentes ao lado esquerdo com o tipo apropriado do resultado
static void bin_check_types(DiagnosticVec *diags, ExprData *lhs, BinOp op,
        const ExprData *rhs) {
    // Como em outras funções, o tipo inválido desliga a verificação
    if(tipo_invalido(lhs->tipo) || tipo_invalido(rhs->tipo)) {
        lhs->tipo = TIPO_NULO;
        return;
    }
    bool ok = true;
    BinClass kind = binop_class[op];
    switch(kind) {
        case BIN_numeric:
        case BIN_relational:
        case BIN_div:
        case BIN_idiv:
            check_num(diags, lhs, &ok);
            check_num(diags, rhs, &ok);
            break;
        case BIN_log:
            check_log(diags, lhs, &ok);
            check_log(diags, rhs, &ok);
            break;
        case BIN_eq:
            if(lhs->tipo.cat == CAT_simples
                    && rhs->tipo.cat == CAT_simples) {
                if(lhs->tipo.as.simples != rhs->tipo.as.simples) {
                    // Espera-se que os tipos sejam simples e iguais
                    diag_unexpected_type2(diags, rhs->loc, rhs->tipo, lhs->tipo);
                    ok = false;
                }
            } else if(lhs->tipo.cat != CAT_simples
                    && rhs->tipo.cat == CAT_simples) {
                diag_unexpected_type2(diags, lhs->loc, lhs->tipo, rhs->tipo);
                ok = false;
            } else if(lhs->tipo.cat == CAT_simples
                    && rhs->tipo.cat != CAT_simples) {
                diag_unexpected_type2(diags, rhs->loc, rhs->tipo, lhs->tipo);
                ok = false;
            } else {
                // Esse é um erro curioso. Nenhum dos tipos é adequado, então
                // deve ser reportado um erro genérico sobre a expressão como
                // um todo
                Loc error_loc = lhs->loc;
                loc_extend(&error_loc, rhs->loc);
                diag_message(diags, error_loc, SEV_error,
                        "não é permitido comparar vetores");
                ok = false;
            }
            break;
    }
    if(!ok) {
        lhs->tipo = TIPO_NULO;
        return; // erro na verificação
    }
    lhs->tipo.cat = CAT_simples;
    switch(kind) {
        case BIN_numeric:
            // Lógica de conversão implícita entre tipos aqui
            lhs->tipo.as.simples = (lhs->tipo.as.simples == TIPO_real
                    || rhs->tipo.as.simples == TIPO_real)
                ? TIPO_real : TIPO_inteiro;
            break;
        case BIN_relational:
        case BIN_log:
        case BIN_eq:
            lhs->tipo.as.simples = TIPO_logico;
            break;
        case BIN_div:
            lhs->tipo.as.simples = TIPO_real;
            break;
        case BIN_idiv:
            lhs->tipo.as.simples = TIPO_inteiro;
            break;
    }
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
        BinOp op = parse_binop(p->current_tok.tipo);
        int precedence = (op >= 0) ? precedence_table[op] : -1;
        if(precedence < min_precedence) return lhs; // encerramos
        loc_extend(&loc, p->current_tok.loc);
        parse_advance_tok(p); // consume operador

        // Processamos a expressão unária que segue
        ExprData rhs_dat;
        Expr *rhs = unary_expr(p, &rhs_dat);
        if(rhs == NULL) return NULL;

        // Devemos agora observar a precedência do próximo operador para
        // determinar onde a expressão que acabamos de processar se encaixa
        BinOp next_op = parse_binop(p->current_tok.tipo);
        int next_prec = (next_op >= 0) ? precedence_table[next_op] : -1;
        if(precedence < next_prec) {
            rhs = binary_rhs(p, rhs, &rhs_dat, precedence + 1);
            if(rhs == NULL) return NULL;
        }
        // Verificação estática de tipos e finalização
        bin_check_types(p->diagnostics, lhs_dat, op, &rhs_dat);
        lhs = expr_binaria_new(&p->expr_ar, lhs, op, rhs);
        loc_extend(&loc, rhs_dat.loc);
        lhs_dat->loc = loc;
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

Expr *parse_expr(ParseState *p, ExprData *data) {
    return binary_expr(p, data);
}
