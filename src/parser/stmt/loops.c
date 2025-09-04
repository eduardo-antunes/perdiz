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
#include "sym.h"
#include "tipos.h"
#include "tipos.h"
#include "parser.h"

#include "def/attr.h"
#include "def/valor.h"
#include "def/tokens.h"

#include "sym/env.h"
#include "ast/stmt.h"
#include "string/view.h"
#include "utils/ptr_vec.h"

Stmt *parse_enquanto(ParseState *p, StmtData *data) {
    data->returns = false;
    parse_advance_tok(p); // consome 'enquanto'
    ExprData cond_dat;
    Expr *cond = parse_expr(p, &cond_dat);
    if(!tipo_contains_s(TIPO_logico, cond_dat.tipo))
        // Espera-se que a condição seja do tipo lógico
        diag_unexpected_type_sim(p->diags, cond_dat, TIPO_logico);

    p->loop_depth += 1;
    StmtData body_dat; // não é usado
    Stmt *body = parse_block(p, &body_dat);
    p->loop_depth -= 1;
    return stmt_enquanto_new(&p->ast, cond, body);
}

// -----------------------------------------------------------------------------

// Processa o corpo de um bloco para, i.e. sem criação de escopo e ajustando
// a profundidade de laço corretamente
static Stmt *para_block(ParseState *p) {
    p->loop_depth += 1;
    StmtData body_dat; // não é usado
    Stmt *body = parse_block_noscope(p, &body_dat);
    p->loop_depth -= 1;
    return body;
}

static Stmt *para_estilo_c(ParseState *p, StringView name) {
    parse_advance_tok(p); // consome '='

    ExprData init_dat;
    bool erro_tipo = false;
    Expr *init = parse_expr(p, &init_dat);
    if(!tipo_contains_s(TIPO_inteiro, init_dat.tipo)) {
        diag_unexpected_type_sim(p->diags, init_dat, TIPO_inteiro);
        erro_tipo = true;
    }
    env_enter_new_scope(&p->env); // escopo do laço
    Symbol controle = env_push_var(&p->env, name,
            erro_tipo ? TIPO_INVAL : init_dat.tipo);

    if(!parse_advance_expect(p, TOK_comma)) {
        env_exit_current_scope(&p->env);
        return NULL;
    }
    ExprData cond_dat;
    Expr *cond = parse_expr(p, &cond_dat);
    if(!tipo_contains_s(TIPO_logico, cond_dat.tipo))
        diag_unexpected_type_sim(p->diags, cond_dat, TIPO_logico);

    if(!parse_advance_expect(p, TOK_comma)) {
        env_exit_current_scope(&p->env);
        return NULL;
    }
    StmtData post_dat; // não é usado
    Stmt *post_instruction = parse_atrib_func(p, &post_dat);
    if(post_instruction == NULL) {
        env_exit_current_scope(&p->env);
        return NULL;
    }
    Stmt *body = para_block(p);
    env_exit_current_scope(&p->env); // fecha escopo do laço
    return stmt_para_new(&p->ast, controle, init, cond, post_instruction, body);
}

static Stmt *para_estilo_pascal(ParseState *p, StringView name) {
    parse_advance_tok(p); // consome 'de'

    ExprData start_dat;
    bool erro_tipo = false;
    Expr *start = parse_expr(p, &start_dat);
    if(!tipo_contains_s(TIPO_inteiro, start_dat.tipo)) {
        diag_unexpected_type_sim(p->diags, start_dat, TIPO_inteiro);
        erro_tipo = true;
    }
    env_enter_new_scope(&p->env); // escopo do laço
    Symbol controle = env_push_var(&p->env, name,
            erro_tipo ? TIPO_INVAL : start_dat.tipo);

    if(!parse_advance_expect(p, TOK_ate)) {
        env_exit_current_scope(&p->env);
        return NULL;
    }
    ExprData end_dat;
    Expr *end = parse_expr(p, &end_dat);
    if(!tipo_contains_s(TIPO_inteiro, end_dat.tipo))
        diag_unexpected_type_sim(p->diags, end_dat, TIPO_inteiro);

    Expr *passo = NULL;
    if(parse_advance_if(p, TOK_passo)) {
        ExprData passo_dat;
        passo = parse_expr(p, &passo_dat);
        if(!tipo_contains_s(TIPO_inteiro, passo_dat.tipo))
            diag_unexpected_type_sim(p->diags, passo_dat, TIPO_inteiro);
    }
    Stmt *body = para_block(p);
    env_exit_current_scope(&p->env); // fecha escopo do laço
    return stmt_para_pascal_new(&p->ast, controle, start, end, passo, body);
}

// -----------------------------------------------------------------------------

// Processa uma regra de iteração de para cada: ['reverso'] ID '<-' lval
static Stmt *regra_para_cada(ParseState *p, void *u) {
    bool err = false;
    bool reverso = parse_advance_if(p, TOK_reverso);
    PtrVec *regras = u;

    bool is_const;
    StringView name = parse_id(p, &is_const);
    if(name.text == NULL) return NULL;
    if(is_const)
        diag_message(p->diags, p->current_tok.loc, SEV_error,
                "a variável de iteração em um laço 'para cada' não pode ser "
                "constante, pois muda a cada iteração");

    if(!parse_advance_expect(p, TOK_left_arrow)) return NULL;
    ExprData col_dat;
    Lval *collection = parse_lval(p, &col_dat);
    if(!tipo_contains_s(TIPO_texto, col_dat.tipo)) {
        diag_unexpected_type_msg(p->diags, col_dat, "um valor do tipo texto");
        err = true;
    }
    Tipo iter_t = err ? TIPO_INVAL : tipo_interno(col_dat.tipo);
    Symbol sym = env_push_var(&p->env, name, iter_t);

    Stmt *regra = stmt_regra_para_cada_new(&p->ast, sym, collection, reverso);
    ptr_vec_push(regras, regra);
    return regra;
}

static Stmt *para_cada(ParseState *p) {
    parse_advance_tok(p); // consome 'cada'
    env_enter_new_scope(&p->env);

    PtrVec *regras = ast_vec_new(&p->ast);
    bool ok = parse_list(p, TOK_comma, TOK_open_curly,
            (ParseFn)regra_para_cada, regras, NULL);
    if(!ok) {
        env_exit_current_scope(&p->env);
        return NULL;
    }
    Stmt *body = para_block(p);
    env_exit_current_scope(&p->env);
    return stmt_para_cada_new(&p->ast, regras, body);
}

// -----------------------------------------------------------------------------

Stmt *parse_para(ParseState *p, StmtData *data) {
    data->returns = false;
    parse_advance_tok(p); // consome 'para'
    if(p->current_tok.tipo == TOK_cada)
        return para_cada(p);

    StringView name = parse_id(p, NULL);
    if(name.text == NULL) return NULL;

    static TipoToken para_inicio[] = { TOK_equal, TOK_de };
    switch(p->current_tok.tipo) {
    case TOK_equal : return para_estilo_c(p, name);
    case TOK_de    : return para_estilo_pascal(p, name);
    case TOK_left_arrow:
        // Nesse caso, a pessoa muito provavelmente esqueceu a
        // palavra-chave 'cada'
        if(!p->panic) diag_message_s(p->diags, p->current_tok.loc,
                SEV_error, "não esperava '<-' nessa posição",
                "Você queria usar um laço para cada?");
        p->panic = true;
        return NULL;
    default:
        if(!p->panic) diag_unexpected_tok_var(p->diags,
                p->current_tok, para_inicio, 2);
        p->panic = true;
        return NULL;
    }
}

// -----------------------------------------------------------------------------

Stmt *parse_pare(ParseState *p, StmtData *data) {
    data->returns = false;
    Loc loc = p->current_tok.loc;
    parse_advance_tok(p); // consome 'pare'
    if(p->loop_depth == 0) {
        diag_message(p->diags, loc, SEV_warning,
                "instrução pare não faz nada fora de um laço");
        return NULL;
    }
    return stmt_pare_new(&p->ast);
}

Stmt *parse_continue(ParseState *p, StmtData *data) {
    data->returns = false;
    Loc loc = p->current_tok.loc;
    parse_advance_tok(p); // consome 'continue'
    if(p->loop_depth == 0) {
        diag_message(p->diags, loc, SEV_warning,
                "instrução continue não faz nada fora de um laço");
        return NULL;
    }
    return stmt_continue_new(&p->ast);
}
