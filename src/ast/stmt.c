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
#include "ast/stmt.h"
#include "tipos.h"
#include "utils/ptr_vec.h"

#define ARENA_impl
#define ARENA_name   StmtArena
#define ARENA_type   Stmt
#define ARENA_(name) stmt_arena_##name
#include "data/arena.h"

Stmt *stmt_new(Ast *ast, TipoStmt tipo) {
    Stmt *s = stmt_arena_new(&ast->stmts);
    s->tipo = tipo;
    return s;
}

// Funções de inicialização ----------------------------------------------------

Stmt *stmt_block_new(Ast *ast, PtrVec *statements) {
    Stmt *s = stmt_new(ast, STMT_block);
    s->as.block.stmts = statements;
    s->as.block.scope = true;
    return s;
}

Stmt *stmt_block_noscope_new(Ast *ast, PtrVec *statements) {
    Stmt *s = stmt_new(ast, STMT_block);
    s->as.block.stmts = statements;
    s->as.block.scope = false;
    return s;
}

Stmt *stmt_seja_new(Ast *ast, Symbol sym, Expr *expr) {
    Stmt *s = stmt_new(ast, STMT_seja);
    s->as.seja.sym = sym;
    s->as.seja.expr = expr;
    return s;
}

Stmt *stmt_atrib_new(Ast *ast, Lval *lval, Expr *expr) {
    Stmt *s = stmt_new(ast, STMT_atrib);
    s->as.atrib.lval = lval;
    s->as.atrib.expr = expr;
    return s;
}

Stmt *stmt_se_senao_new(Ast *ast, Expr *cond, Stmt *se, Stmt *senao) {
    Stmt *s = stmt_new(ast, STMT_se_senao);
    s->as.se_senao.cond = cond;
    s->as.se_senao.se = se;
    s->as.se_senao.senao = senao;
    return s;
}

Stmt *stmt_caso_new(Ast *ast, Expr *cond, Stmt *body) {
    Stmt *s = stmt_new(ast, STMT_caso);
    s->as.caso.cond = cond;
    s->as.caso.body = body;
    return s;
}

Stmt *stmt_escolha_new(Ast *ast, Lval *lval, TipoSimples lval_dt,
        PtrVec *casos, Stmt *padrao) {
    Stmt *s = stmt_new(ast, STMT_escolha);
    s->as.escolha.lval = lval;
    s->as.escolha.lval_dt = lval_dt;
    s->as.escolha.casos = casos;
    s->as.escolha.padrao = padrao;
    return s;
}

Stmt *stmt_enquanto_new(Ast *ast, Expr *cond, Stmt *body) {
    Stmt *s = stmt_new(ast, STMT_enquanto);
    s->as.enquanto.cond = cond;
    s->as.enquanto.body = body;
    return s;
}

Stmt *stmt_para_new(Ast *ast, Symbol i, Expr *init,
        Expr *cond, Stmt *post, Stmt *body) {
    Stmt *s = stmt_new(ast, STMT_para);
    s->as.para.i = i;
    s->as.para.init = init;
    s->as.para.cond = cond;
    s->as.para.post = post;
    s->as.para.body = body;
    return s;
}

Stmt *stmt_para_pascal_new(Ast *ast, Symbol i, Expr *start,
        Expr *end, Expr *passo, Stmt *body) {
    Stmt *s = stmt_new(ast, STMT_para_pascal);
    s->as.para_pascal.i = i;
    s->as.para_pascal.start = start;
    s->as.para_pascal.end = end;
    s->as.para_pascal.passo = passo;
    s->as.para_pascal.body = body;
    return s;
}

Stmt *stmt_regra_para_cada_new(Ast *ast, Symbol i, Lval *lval, bool rev) {
    Stmt *s = stmt_new(ast, STMT_para_cada_r);
    s->as.para_cada_r.lval = lval;
    s->as.para_cada_r.i = i;
    s->as.para_cada_r.reverso = rev;
    return s;
}

Stmt *stmt_para_cada_new(Ast *ast, PtrVec *regras, Stmt *body) {
    Stmt *s = stmt_new(ast, STMT_para_cada);
    s->as.para_cada.regras = regras;
    s->as.para_cada.body = body;
    return s;
}

Stmt *stmt_pare_new(Ast *ast) {
    return stmt_new(ast, STMT_pare);
}

Stmt *stmt_continue_new(Ast *ast) {
    return stmt_new(ast, STMT_continue);
}

Stmt *stmt_retorne_new(Ast *ast, Expr *expr_retorno) {
    Stmt *s = stmt_new(ast, STMT_retorne);
    s->as.retorne = expr_retorno;
    return s;
}

Stmt *stmt_func_decl_new(Ast *ast, Symbol sym, Stmt *body) {
    Stmt *s = stmt_new(ast, STMT_func_decl);
    s->as.func_decl.sym = sym;
    s->as.func_decl.body = body;
    return s;
}

Stmt *stmt_func_new(Ast *ast, Call call) {
    Stmt *s = stmt_new(ast, STMT_func);
    s->as.func = call;
    return s;
}

Stmt *stmt_estrut_new(Ast *ast, Symbol sym) {
    Stmt *s = stmt_new(ast, STMT_estrut);
    s->as.estrut = sym;
    return s;
}
