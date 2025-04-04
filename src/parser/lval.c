#include <assert.h>
#include <stdbool.h>
#include <stdint.h>

#include "loc.h"
#include "sym/core.h"
#include "valor.h"
#include "tokens.h"
#include "parser.h"

#include "tipos.h"
#include "sym/env.h"
#include "string/view.h"

#include "ast/lval.h"
#include "diag/core.h"

// Processa uma referência consistindo em um único símbolo, i.e um acesso a uma
// constante ou variável
static Lval *sym_ref(ParseState *p, ExprData *data) {
    switch(p->current_tok.tipo) {
        case TOK_ident: data->is_const = false; break;
        case TOK_const: data->is_const = true; break;
        default:
            if(!p->panic) diag_unexpected_tok_msg(p->diagnostics,
                    p->current_tok, "uma variável ou constante");
            p->panic = true;
            return NULL;
    }
    StringView name = p->current_tok.as.texto;
    SymbolId sym = env_resolve(&p->env, name);
    if(sym == NO_SYMBOL) {
        // Referência a um símbolo indefinido
        diag_undefined_ref(p->diagnostics, p->current_tok.loc,
                p->current_tok.as.texto, data->is_const ? SYM_const : SYM_var);
        data->tipo = TIPO_INVAL;

        // Para previnir cascatas de erros relacionadas ao mesmo símbolo,
        // nós o declaramos no escopo atual com tipo inválido
        env_push_var(&p->env, name, TIPO_INVAL);
    } else data->tipo = env_get_tipo(&p->env, sym);

    data->loc = p->current_tok.loc;
    parse_advance_tok(p); // consome o token do símbolo
    return lval_symbol_new(&p->ast, sym);
}

Lval *parse_lval(ParseState *p, ExprData *data) {
    Lval *base = sym_ref(p, data), *ref = base;

    // No momento, a única forma de acesso mais sofisticada que um acesso
    // simples a uma variável ou constante é a indexação de vetor
    while(p->current_tok.tipo == TOK_open_square) {
        Loc open_square = p->current_tok.loc;
        parse_advance_tok(p); // consome '['

        ExprData index_dat;
        Expr *index = parse_expr(p, &index_dat);
        if(index == NULL) return NULL;
        // Logicamente, os tipos envolvidos devem ser checados. A coisa sendo
        // indexada deve ser de um tipo vetorial e o índice deve ser uma
        // expressão do tipo inteiro
        if(!tipo_vetor(data->tipo))
            diag_unexpected_type_msg(p->diagnostics, *data,
                    "um vetor qualquer");
        else if(!tipo_contains_s(TIPO_inteiro, index_dat.tipo))
            diag_unexpected_type_sim(p->diagnostics, index_dat, TIPO_inteiro);
        // Se a expressão é constante, é possível checar se o índice está dentro
        // do permitido
        else if(index_dat.is_const) {
            int64_t tam = tipo_vetor_tam(data->tipo);
            if(index->as.inteiro < 0 || (tam >= 0 && index->as.inteiro >= tam))
                diag_out_of_bounds(p->diagnostics, index_dat.loc, tam);
        }

        // Calculando a localização a partir dos componentes
        loc_extend(&data->loc, open_square);
        loc_extend(&data->loc, index_dat.loc);
        if(p->current_tok.tipo != TOK_close_square) {
            if(!p->panic) diag_message(p->diagnostics, open_square, SEV_error,
                    "colchete aberto não foi fechado");
            p->panic = true;
            return NULL;
        } else {
            loc_extend(&data->loc, p->current_tok.loc);
            parse_advance_tok(p); // consome ']'
        }

        // O tipo assumido é o tipo interno do vetor base, a não ser que tenha
        // ocorrido algum erro de tipagem. Nenhum acesso é considerado constante
        data->is_const = false;
        data->tipo = tipo_interno(data->tipo);
        ref = lval_arr_position_new(&p->ast, ref, index);
    }
    return ref;
}
