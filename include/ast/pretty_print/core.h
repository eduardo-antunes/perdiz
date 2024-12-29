#pragma once

// Impressão legível da árvore sintática abstrata. Esse é um recurso valioso de
// depuração da análise sintática. Utiliza um formato simplificado para não
// complicar demais a lógica de impressão

void print_indent(int level);

typedef struct expr Expr;
typedef void (*ExprPrinter)(const Expr *, int); // impressores de expressão

void expr_pretty_print_with(const Expr *expr, int level);

void expr_pretty_print(const Expr *expr);

typedef struct stmt Stmt;
typedef void (*StmtPrinter)(const Stmt *, int); // impressores de instrução

void stmt_pretty_print_with(const Stmt *stmt, int level);

void stmt_pretty_print(const Stmt *stmt);
