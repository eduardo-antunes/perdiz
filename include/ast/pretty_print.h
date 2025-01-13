#pragma once

// Impressão legível da árvore sintática abstrata. Esse é um recurso valioso de
// depuração da análise sintática. Utiliza um formato simplificado para não
// complicar demais a lógica de impressão

#include "ast/expr/core.h"
#include "ast/lval/core.h"
#include "ast/stmt/core.h"

#define X(name) void expr_##name##_print(const Expr *expr, int n);
LIST_OF_EXPRS
#undef X

#define X(name) void lval_##name##_print(const Lval *lval, int n);
LIST_OF_LVALUES
#undef X

#define X(name) void stmt_##name##_print(const Stmt *stmt, int n);
LIST_OF_STATEMENTS
#undef X

// Cor utilizada para dar destaque nos nós internos da AST
#define COLOR_ast COLOR_blue

// Imprimem com um nível particular n de indentação
void expr_pretty_print_with(const Expr *expr, int n);
void lval_pretty_print_with(const Lval *lval, int n);
void stmt_pretty_print_with(const Stmt *stmt, int n);

// Imprime instrução com nível de indentação 0. Perfeito para imprimir o
// programa como um todo de forma legível
void stmt_pretty_print(const Stmt *stmt);
