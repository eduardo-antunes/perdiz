#include <stddef.h>
#include <stdio.h>

#include "ansi.h"
#include "utils/vec.h"
#include "symbols/core.h"

#include "ast/stmt/core.h"
#include "ast/pretty_print.h"

void stmt_block_print(const Stmt *stmt, int n) {
    int inc = (n > 0) ? 1 : 0;
    if(n > 0) printf(COLOR_ast "faça:\n" COLOR_reset);
    for(size_t i = 0; i < stmt->as.block->count; ++i)
        stmt_pretty_print_with((Stmt *) stmt->as.block->contents[i], n + inc);
}

void stmt_seja_print(const Stmt *stmt, int n) {
    printf(COLOR_ast "seja " COLOR_reset "$" SYM_FMT
            COLOR_ast ":\n" COLOR_reset, stmt->as.seja.sym);
    expr_pretty_print_with(stmt->as.seja.expr, n + 1);
}

void stmt_atrib_print(const Stmt *stmt, int n) {
    printf(COLOR_ast "atribui:\n" COLOR_reset);
    lval_pretty_print_with(stmt->as.atrib.lval, n + 1);
    expr_pretty_print_with(stmt->as.atrib.expr, n + 1);
}

void stmt_se_print(const Stmt *stmt, int n) {
    printf(COLOR_ast "se:\n" COLOR_reset);
    expr_pretty_print_with(stmt->as.se.condition, n + 1);
    stmt_pretty_print_with(stmt->as.se.then_do, n + 1);

    if(stmt->as.se.else_do != NULL)
        stmt_pretty_print_with(stmt->as.se.else_do, n + 1);
}

void stmt_caso_print(const Stmt *stmt, int n) {
    bool padrao = (stmt->as.caso.condition == NULL);
    const char *name = padrao ? "padrão" : "caso";
    printf(COLOR_ast "%s:\n" COLOR_reset, name);

    if(!padrao) expr_pretty_print_with(stmt->as.caso.condition, n + 1);
    stmt_pretty_print_with(stmt->as.caso.then_do, n + 1);
}

void stmt_escolha_print(const Stmt *stmt, int n) {
    printf(COLOR_ast "escolha:\n" COLOR_reset);
    lval_pretty_print_with(stmt->as.escolha.controle, n + 1);
    GenericVec *vec = stmt->as.escolha.casos;
    for(size_t i = 0; i < vec->count; ++i)
        stmt_pretty_print_with((Stmt *) vec->contents[i], n + 1);
}

void stmt_enquanto_print(const Stmt *stmt, int n) {
    printf(COLOR_ast "enquanto:\n" COLOR_reset);
    expr_pretty_print_with(stmt->as.enquanto.condition, n + 1);
    stmt_pretty_print_with(stmt->as.enquanto.body, n + 1);
}

void stmt_para_print(const Stmt *stmt, int n) {
    printf(COLOR_ast "para " COLOR_reset "$" SYM_FMT
            COLOR_ast ":\n" COLOR_reset, stmt->as.para.controle);
    expr_pretty_print_with(stmt->as.para.init, n + 1);
    expr_pretty_print_with(stmt->as.para.condition, n + 1);
    stmt_pretty_print_with(stmt->as.para.post, n + 1);
    stmt_pretty_print_with(stmt->as.para.body, n + 1);
}

void stmt_para_pascal_print(const Stmt *stmt, int n) {
    printf(COLOR_ast "para_pascal " COLOR_reset "$" SYM_FMT
            COLOR_ast ":\n" COLOR_reset, stmt->as.para_pascal.controle);
    expr_pretty_print_with(stmt->as.para_pascal.start, n + 1);
    expr_pretty_print_with(stmt->as.para_pascal.end, n + 1);
    expr_pretty_print_with(stmt->as.para_pascal.passo, n + 1);
    stmt_pretty_print_with(stmt->as.para_pascal.body, n + 1);
}

void stmt_para_cada_print(const Stmt *stmt, int n) {
    printf(COLOR_ast "para_cada " COLOR_reset "$" SYM_FMT
            COLOR_ast ":\n" COLOR_reset, stmt->as.para_cada.iter_sym);
    expr_pretty_print_with(stmt->as.para_cada.collection, n + 1);
    stmt_pretty_print_with(stmt->as.para_cada.body, n + 1);
}

void stmt_chega_print(const Stmt *stmt, int n) {
    printf(COLOR_ast "chega\n" COLOR_reset);
}

void stmt_proximo_print(const Stmt *stmt, int n) {
    printf(COLOR_ast "próximo\n" COLOR_reset);
}
