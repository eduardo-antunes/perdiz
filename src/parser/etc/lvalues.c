#include <assert.h>
#include <stdbool.h>

#include "loc.h"
#include "valor.h"
#include "tokens.h"
#include "parser.h"

#include "tipos/core.h"
#include "symbols/env.h"
#include "strings/view.h"

#include "ast/lval/init_utils.h"
#include "diagnostics/init_utils.h"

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
    StringView name = p->scan.last_texto;
    SymbolId sym = env_resolve(&p->env, name);
    if(sym == NO_SYMBOL) {
        // Referência a um símbolo indefinido
        diag_undefined_ref(p->diagnostics, p->current_tok.loc,
                p->scan.last_texto, data->is_const);
        data->tipo = TIPO_INVAL;

        // Para previnir cascatas de erros relacionadas ao mesmo símbolo,
        // nós o declaramos no escopo atual com tipo inválido
        env_declare(&p->env, name, TIPO_INVAL, VALOR_NULO);
    } else data->tipo = env_get_tipo(&p->env, sym);

    data->loc = p->current_tok.loc;
    parse_advance_tok(p); // consome o token do símbolo
    return lval_sym_new(&p->lvalues, sym);
}

Lval *parse_lvalue(ParseState *p, ExprData *data) {
    Lval *base = sym_ref(p, data), *ref = base;

    // No momento, a única forma de acesso mais sofisticada que um acesso
    // simples a uma variável ou constante é a indexação de vetor
    while(p->current_tok.tipo == TOK_open_square) {
        Loc open_square = p->current_tok.loc;
        parse_advance_tok(p); // consome '['

        bool ok = true, vet = true;
        ExprData index_dat;
        Expr *index = parse_expr(p, &index_dat);
        if(index == NULL) return NULL;
        // Logicamente, os tipos envolvidos devem ser checados. A coisa sendo
        // indexada deve ser de um tipo vetorial e o índice deve ser uma
        // expressão do tipo inteiro
        if(ok && data->tipo.cat != CAT_vetor) {
            if(!tipo_inval(data->tipo)) {
                diag_unexpected_type_msg(p->diagnostics, *data,
                        "Apenas vetores podem ser indexados");
                ok = false;
            }
            vet = false;
        }
        if(ok && !tipo_contains_s(TIPO_inteiro, index_dat.tipo)) {
            diag_unexpected_type_msg(p->diagnostics, index_dat,
                    "Apenas expressões inteiras podem ser usadas como índices "
                    "de vetores");
            ok = false;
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
        data->tipo = vet ? data->tipo.as.vetor->tipo_interno : TIPO_INVAL;
        ref = lval_arr_position_new(&p->lvalues, ref, index);
    }
    return ref;
}
