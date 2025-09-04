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

#include <stdio.h>
#include <inttypes.h>

#include "utils/ansi.h"
#include "utils/ptr_vec.h"

#include "sym.h"
#include "ast.h"
#include "tipos.h"

#define COLOR_ast COLOR_green

static void expr_print(const Expr *, int);
static void lval_print(const Lval *, int);
static void stmt_print(const Stmt *, int);

static void print_indent(int n) {
    static const char *indent_str = "  ";
    for(int i = 0; i < n; ++i) printf("%s", indent_str);
}

static void call_print(Call func_call, int n) {
    if(func_call.sym == NO_SYMBOL) {
        printf("chama-função $-1\n");
        return;
    }
    printf(COLOR_ast "chama-função " COLOR_reset "$%d"
            COLOR_ast ":\n" COLOR_reset, func_call.sym);

    Args *args = func_call.args;
    for(int i = 0; i < args->count; ++i) {
        if(args->contents[i].ref) lval_print(args->contents[i].as.ref, n + 1);
        else expr_print(args->contents[i].as.val, n + 1);
    }
}

// -----------------------------------------------------------------------------

typedef void (*ExprPrinter)(const Expr *, int);

static void expr_inteiro_print(const Expr *expr, int n) {
    printf("%" PRId32 "\n", expr->as.inteiro);
}

static void expr_real_print(const Expr *expr, int n) {
    printf("%g\n", expr->as.real);
}

static void expr_logico_print(const Expr *expr, int n) {
    printf("%s\n", expr->as.logico ? "verdadeiro" : "falso");
}

static void expr_texto_print(const Expr *expr, int n) {
    StringView str = expr->as.texto;
    if(str.text == NULL) {
        printf("<string-nula>\n");
        return;
    }
    printf("\"%s\"\n", SV_fmt(str));
}

static void expr_carac_print(const Expr *expr, int n) {
    char enc[5];
    unicode_encode_utf8(expr->as.carac, enc);
    printf("'%s'\n", enc);
}

static void expr_lval_print(const Expr *expr, int n) {
    lval_print(expr->as.lval, n);
}

static void expr_unaria_print(const Expr *expr, int n) {
    printf(COLOR_ast "%s:\n" COLOR_reset, unop_text[expr->as.unaria.op]);
    expr_print(expr->as.unaria.rhs, n + 1);
}

static void expr_binaria_print(const Expr *expr, int n) {
    printf(COLOR_ast "%s:\n" COLOR_reset, binop_text[expr->as.binaria.op]);
    expr_print(expr->as.binaria.lhs, n + 1);
    expr_print(expr->as.binaria.rhs, n + 1);
}

static void expr_tipo_conv_print(const Expr *expr, int n) {
    printf(COLOR_ast "conversão-tipo:\n" COLOR_reset);
    expr_print(expr->as.tipo_conv.lhs, n + 1);
    print_indent(n + 1);
    tipo_print(stdout, expr->as.tipo_conv.tipo);
    printf("\n");
}

static void expr_func_print(const Expr *expr, int n) {
    call_print(expr->as.func, n);
}

static void expr_vetor_print(const Expr *expr, int n) {
    if(expr->as.vetor == NULL || expr->as.vetor->count == 0) {
        printf(COLOR_ast "vetor" COLOR_reset "[0]\n");
        return;
    }
    printf(COLOR_ast "vetor" COLOR_reset "[%d]"
            COLOR_ast ":\n" COLOR_reset, expr->as.vetor->count);
    for(int i = 0; i < expr->as.vetor->count; ++i)
        expr_print((Expr *) expr->as.vetor->contents[i], n + 1);
}

static void expr_estrut_print(const Expr *expr, int n) {
    printf(COLOR_ast "estrutura-literal:\n" COLOR_reset);
    if(expr->as.estrut == NULL) return;
    for(int i = 0; i < expr->as.estrut->count; ++i)
        expr_print((Expr *) expr->as.estrut->contents[i], n + 1);
}

// -----------------------------------------------------------------------------

typedef void (*LvalPrinter)(const Lval *lval, int n);

static void lval_sym_print(const Lval *lval, int n) {
    if(lval->as.sym == NO_SYMBOL) printf("$-1\n");
    else printf("$%d" "\n", lval->as.sym);
}

static void lval_arr_print(const Lval *lval, int n) {
    printf(COLOR_ast "acesso-vetor:\n" COLOR_reset);
    lval_print(lval->as.arr.base,  n + 1);
    expr_print(lval->as.arr.index, n + 1);
}

static void lval_estrut_print(const Lval *lval, int n) {
    printf(COLOR_ast "acesso-estrutura:\n" COLOR_reset);
    lval_print(lval->as.estrut.base, n + 1);
    print_indent(n + 1);
    printf("@%d\n", lval->as.estrut.field);
}

// -----------------------------------------------------------------------------

typedef void (*StmtPrinter)(const Stmt *stmt, int n);

static void stmt_block_print(const Stmt *stmt, int n) {
    int inc = (n > 0) ? 1 : 0;
    if(n > 0) printf(COLOR_ast "faça:\n" COLOR_reset);
    PtrVec *vec = stmt->as.block.stmts;
    for(int i = 0; i < vec->count; ++i)
        stmt_print((Stmt *) vec->contents[i], n + inc);
}

static void stmt_seja_print(const Stmt *stmt, int n) {
    printf(COLOR_ast "seja " COLOR_reset "$%d"
            COLOR_ast ":\n" COLOR_reset, stmt->as.seja.sym);
    expr_print(stmt->as.seja.expr, n + 1);
}

static void stmt_atrib_print(const Stmt *stmt, int n) {
    printf(COLOR_ast "atribui:\n" COLOR_reset);
    lval_print(stmt->as.atrib.lval, n + 1);
    expr_print(stmt->as.atrib.expr, n + 1);
}

static void stmt_se_senao_print(const Stmt *stmt, int n) {
    printf(COLOR_ast "se:\n" COLOR_reset);
    expr_print(stmt->as.se_senao.cond, n + 1);
    stmt_print(stmt->as.se_senao.se,   n + 1);

    if(stmt->as.se_senao.senao != NULL)
        stmt_print(stmt->as.se_senao.senao, n + 1);
}

static void stmt_caso_print(const Stmt *stmt, int n) {
    printf(COLOR_ast "caso:\n" COLOR_reset);
    expr_print(stmt->as.caso.cond, n + 1);
    stmt_print(stmt->as.caso.body, n + 1);
}

static void stmt_escolha_print(const Stmt *stmt, int n) {
    printf(COLOR_ast "escolha:\n" COLOR_reset);
    lval_print(stmt->as.escolha.lval, n + 1);
    PtrVec *vec = stmt->as.escolha.casos;
    for(int i = 0; i < vec->count; ++i)
        stmt_print((Stmt *) vec->contents[i], n + 1);
    if(stmt->as.escolha.padrao != NULL) {
        print_indent(n + 1);
        printf(COLOR_ast "padrão:\n" COLOR_reset);
        stmt_print(stmt->as.escolha.padrao, n + 2);
    }
}

static void stmt_enquanto_print(const Stmt *stmt, int n) {
    printf(COLOR_ast "enquanto:\n" COLOR_reset);
    expr_print(stmt->as.enquanto.cond, n + 1);
    stmt_print(stmt->as.enquanto.body,      n + 1);
}

static void stmt_para_print(const Stmt *stmt, int n) {
    printf(COLOR_ast "para " COLOR_reset "$%d"
            COLOR_ast ":\n" COLOR_reset, stmt->as.para.i);
    expr_print(stmt->as.para.init, n + 1);
    expr_print(stmt->as.para.cond, n + 1);
    stmt_print(stmt->as.para.post, n + 1);
    stmt_print(stmt->as.para.body, n + 1);
}

static void stmt_para_pascal_print(const Stmt *stmt, int n) {
    printf(COLOR_ast "para_pascal " COLOR_reset "$%d"
            COLOR_ast ":\n" COLOR_reset, stmt->as.para_pascal.i);
    expr_print(stmt->as.para_pascal.start, n + 1);
    expr_print(stmt->as.para_pascal.end,   n + 1);
    expr_print(stmt->as.para_pascal.passo, n + 1);
    stmt_print(stmt->as.para_pascal.body,  n + 1);
}

static void stmt_para_cada_r_print(const Stmt *stmt, int n) {
    bool rev = stmt->as.para_cada_r.reverso;
    if(!rev) printf("$%d <-\n", stmt->as.para_cada_r.i);
    else printf("reverso $%d <-\n", stmt->as.para_cada_r.i);
    lval_print(stmt->as.para_cada_r.lval, n + 1);
}

static void stmt_para_cada_print(const Stmt *stmt, int n) {
    printf(COLOR_ast "para_cada:\n" COLOR_reset);
    PtrVec *regras = stmt->as.para_cada.regras;
    for(int i = 0; i < regras->count; ++i)
        stmt_print(regras->contents[i], n + 1);
    stmt_print(stmt->as.para_cada.body, n + 1);
}

static void stmt_pare_print(const Stmt *stmt, int n) {
    printf(COLOR_ast "pare\n" COLOR_reset);
}

static void stmt_continue_print(const Stmt *stmt, int n) {
    printf(COLOR_ast "continue\n" COLOR_reset);
}

static void stmt_retorne_print(const Stmt *stmt, int n) {
    printf(COLOR_ast "retorne:\n" COLOR_reset);
    expr_print(stmt->as.retorne, n + 1);
}

static void stmt_func_decl_print(const Stmt *stmt, int n) {
    printf(COLOR_ast "declara-função " COLOR_reset "$%d"
            COLOR_ast ":\n" COLOR_reset, stmt->as.func_decl.sym);
    stmt_print(stmt->as.func_decl.body, n + 1);
}

static void stmt_func_print(const Stmt *stmt, int n) {
    call_print(stmt->as.func, n);
}

static void stmt_estrut_print(const Stmt *stmt, int n) {
    printf(COLOR_ast "declara-estrutura " COLOR_reset "$%d" "\n",
            stmt->as.estrut);
}

// -----------------------------------------------------------------------------

static const ExprPrinter expr_tipo_print[NUM_EXPR] = {
# define X(name) [ EXPR_##name ] = expr_##name##_print,
    LIST_exprs
# undef X
};

static const LvalPrinter lval_tipo_print[NUM_LVAL] = {
# define X(name) [ LVAL_##name ] = lval_##name##_print,
    LIST_lvals
# undef X
};

static const StmtPrinter stmt_tipo_print[NUM_STATEMENTS] = {
# define X(name) [ STMT_##name ] = stmt_##name##_print,
    LIST_stmts
# undef X
};

static void expr_print(const Expr *expr, int n) {
    if(expr == NULL) return;
    if(expr->tipo != EXPR_lval) print_indent(n);
    expr_tipo_print[expr->tipo](expr, n);
}

static void lval_print(const Lval *lval, int n) {
    if(lval == NULL) return;
    print_indent(n);
    lval_tipo_print[lval->tipo](lval, n);
}

static void stmt_print(const Stmt *stmt, int n) {
    if(stmt == NULL) return;
    print_indent(n);
    stmt_tipo_print[stmt->tipo](stmt, n);
}

// -----------------------------------------------------------------------------

void ast_print(const Ast *ast) {
    stmt_print(ast->root, 0);
}
