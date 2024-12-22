#pragma once

// Impressão legível da árvore sintática abstrata. Esse é um recurso valioso de
// depuração da análise sintática. Utiliza um formato simplificado para não
// complicar demais a lógica de impressão

typedef struct expr Expr;
typedef void (*ExprPrinter)(const Expr *, int); // assinatura de impressores

void print_indent(int level);

void expr_pretty_print_with(const Expr *expr, int level);

void expr_pretty_print(const Expr *expr);
