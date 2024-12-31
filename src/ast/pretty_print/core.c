#include <stdio.h>

#include "ast/stmt/core.h"
#include "ast/expr/core.h"
#include "ast/pretty_print.h"

typedef void (*ExprPrinter)(const Expr *expr, int level);
typedef void (*StmtPrinter)(const Stmt *stmt, int level);

static const ExprPrinter expr_tipo_print[NUM_EXPR] = {
# define X(name) [ EXPR_##name ] = expr_##name##_print,
    LIST_OF_EXPRS
# undef X
};

static const StmtPrinter stmt_tipo_print[NUM_STATEMENTS] = {
# define X(name) [ STMT_##name ] = stmt_##name##_print,
    LIST_OF_STATEMENTS
# undef X
};

static void print_indent(int level) {
    const char *indent_str = "  ";
    for(int i = 0; i < level; ++i) printf("%s", indent_str);
}

void expr_pretty_print_with(const Expr *expr, int level) {
    print_indent(level);
    if(expr == NULL) printf("NULL\n");
    else expr_tipo_print[expr->tipo](expr, level);
}

void stmt_pretty_print_with(const Stmt *stmt, int level) {
    print_indent(level);
    if(stmt == NULL) printf("NULL\n");
    else stmt_tipo_print[stmt->tipo](stmt, level);
}

void stmt_pretty_print(const Stmt *stmt) {
    stmt_pretty_print_with(stmt, 0);
}
