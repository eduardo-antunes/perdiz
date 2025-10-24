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

#include "ast.h"
#include "def/loc.h"
#include "diag.h"
#include "tipos.h"
#include "parser.h"

#include "ast/lval.h"
#include "ast/stmt.h"

#include "def/attr.h"
#include "def/tokens.h"
#include "utils/ptr_vec.h"

Stmt *parse_se_senao(ParseState *p, StmtData *data) {
    data->returns = false;
    parse_advance_tok(p); // consome 'se'
    ExprData cond_dat;
    Expr *cond = parse_expr(p, &cond_dat);
    if(!tipo_contains_s(TIPO_logico, cond_dat.tipo))
        // Espera-se que a condição seja do tipo lógico
        diag_unexpected_type_sim(p->diags, cond_dat, TIPO_logico);

    StmtData se_dat, senao_dat;
    Stmt *se = parse_block(p, &se_dat), *senao = NULL;
    if(parse_advance_if(p, TOK_senao)) {
        senao = (p->current_tok.tipo == TOK_se)
            ? parse_se_senao(p, &senao_dat)
            : parse_block(p, &senao_dat);

        // Um se-senão será um retorno lógico se possuir ambos os caminhos
        // e ambos corresponderem a retornos lógicos
        data->returns = se_dat.returns && senao_dat.returns;
    }
    return stmt_se_senao_new(&p->ast, cond, se, senao);
}

// -----------------------------------------------------------------------------

// Sincronização no bloco de escolha
static void escolha_sync(ParseState *p) {
    while(p->panic) {
        switch(p->current_tok.tipo) {
        case TOK_caso:
        case TOK_padrao:
        case TOK_open_curly:
        case TOK_close_curly:
        case TOK_end:
            p->panic = false;
            break;
        default:
            parse_advance_tok(p);
        }
    }
}

typedef struct {
    Stmt *padrao;
    PtrVec *casos;
    TipoSimples t;    // tipo do lvalue sendo escolhido
    bool has_padrao;  // possui um caso padrão?
    bool returns;     // pode ser um retorno lógico?
    bool const_conds; // condições devem ser constantes?
    bool empty_case;  // algum caso vazio sem fallthrough?
    Loc empty_case_loc; // localização do caso vazio
} EscolhaUserdata;

// Processa um único caso da estrutura escolha-caso, apesar do nome
static bool escolha_caso(ParseState *p, EscolhaUserdata *data) {
    bool ok = true;
    bool padrao = false;
    Loc caso_loc = p->current_tok.loc;
    static TipoToken start[] = { TOK_caso, TOK_padrao };
    switch(p->current_tok.tipo) {
    case TOK_caso:
        parse_advance_tok(p); // consome 'caso'
        break;
    case TOK_padrao:
        padrao = true;
        data->has_padrao = true;
        if(data->padrao != NULL)
            diag_message(p->diags, caso_loc, SEV_error,
                    "mais de um caso padrão no escolha");
        parse_advance_tok(p); // consome 'padrão'
        break;
    case TOK_open_curly:
        // Isso é um erro, e possivelmente aconteceu por conta de uma
        // sincronização mais cedo. Um bloco solto pode, apesar disso,
        // ser ainda analisado
        diag_unexpected_tok_var(p->diags, p->current_tok, start, 2);
        ok = false;
        break;
    default:
        if(!p->panic) diag_unexpected_tok_var(p->diags,
                p->current_tok, start, 2);
        p->panic = true;
        return false;
    }
    ExprData cond_dat;
    Expr *cond = parse_optexpr(p, &cond_dat);
    if(cond != NULL) {
        loc_extend(&caso_loc, cond_dat.loc);
        if(padrao) diag_message(p->diags, cond_dat.loc, SEV_error,
                "condição no caso padrão");
        if(!tipo_contains_s(data->t, cond_dat.tipo))
            diag_unexpected_type(p->diags, cond_dat, tipo_simples_new(data->t));
        else if(data->const_conds && !cond_dat.is_const)
            diag_message(p->diags, cond_dat.loc, SEV_error,
                    "esperava uma expressão constante");
    } else {
        if(!padrao && ok) diag_unexpected_tok_msg(p->diags,
                p->current_tok, "uma expressão");
        escolha_sync(p); // caso um erro tenha ocorrido
    }

    StmtData body_dat;
    Stmt *body = NULL;
    switch(p->current_tok.tipo) {
    case TOK_colon:
        parse_advance_tok(p); // consome ':'
        if(p->current_tok.tipo == TOK_caso
                || p->current_tok.tipo == TOK_padrao
                || p->current_tok.tipo == TOK_close_curly
                || p->current_tok.tipo == TOK_end) {
            data->empty_case = true;
            data->empty_case_loc = caso_loc;
            break;
        }
        // fallthrough
    case TOK_open_curly:
        body = (p->current_tok.tipo == TOK_open_curly)
            ? parse_block(p, &body_dat)
            : parse_block_escolha(p, &body_dat, padrao);
        data->empty_case = false;
        if(!body_dat.returns)
            // O escolha somente será um retorno lógico se todos os seus casos
            // forem retornos lógicos
            data->returns = false;
        break;
    default:
        data->empty_case = true;
        data->empty_case_loc = caso_loc;
    }

    if(padrao) data->padrao = body;
    else ptr_vec_push(data->casos, stmt_caso_new(&p->ast, cond, body));
    return true;
}

// Conteúdos do bloco de escolha
static void *escolha_contents(ParseState *p, void *data_) {
    EscolhaUserdata *data = data_;
    escolha_sync(p); // saímos do modo de pânico
    while(p->current_tok.tipo != TOK_close_curly
            && p->current_tok.tipo != TOK_end) {
        if(!escolha_caso(p, data)) {
            escolha_sync(p);
            continue;
        }
        escolha_sync(p);
    }
    return data->casos;
}

// -----------------------------------------------------------------------------

Stmt *parse_escolha(ParseState *p, StmtData *data) {
    Loc escolha_loc = p->current_tok.loc;
    parse_advance_tok(p); // consome 'escolha'
    // O lvalue sendo escolhido poder omitido. Isso transforma a estrutura de
    // escolha em uma sintaxe alternativa para uma cadeia de se-senão,
    // eliminando a exigência de que as condições sejam constantes
    Lval *lval = NULL;
    bool const_conds = false;
    TipoSimples t = TIPO_logico;
    if(p->current_tok.tipo != TOK_open_curly) {
        ExprData lval_dat;
        lval = parse_lval(p, &lval_dat);
        loc_extend(&escolha_loc, lval_dat.loc);
        if(lval_dat.tipo.cat != CAT_simples) {
            diag_unexpected_type_msg(p->diags, lval_dat,
                    "um valor de tipo simples");
            t = TIPO_invalido;
        } else t = lval_dat.tipo.as.simples;
        if(t != TIPO_texto) const_conds = true;
    }
    EscolhaUserdata u = {
        .casos = ast_vec_new(&p->ast), .padrao = NULL,
        .t = t,
        .has_padrao = false,
        .returns = true, // inicialmente assume que é um retorno
        .const_conds = const_conds,
        .empty_case = true,
        .empty_case_loc = escolha_loc,
    };
    PtrVec *casos = parse_delims(p,
            TOK_open_curly, TOK_close_curly,
            escolha_contents, &u, NULL,
            "chave aberta não foi fechada");
    // Alguns avisos sobre o escolha-caso
    if(!u.has_padrao)
        diag_message(p->diags, escolha_loc, SEV_warning,
                "escolha não possui um caso padrão");
    if(u.empty_case)
        diag_message(p->diags, u.empty_case_loc, SEV_warning,
                "caso sem nenhum corpo associado");

    // Um caso realmente vazio previne que o escolha seja um retorno lógico;
    // também é necessário que haja um caso padrão
    data->returns = u.returns && !u.empty_case && u.has_padrao;
    return stmt_escolha_new(&p->ast, lval, t, casos, u.padrao);
}
