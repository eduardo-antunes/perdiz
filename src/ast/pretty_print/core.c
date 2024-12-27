#include <stdio.h>

#include "ast/expr/core.h"
#include "ast/pretty_print/core.h"
#include "ast/pretty_print/expr_printers.h" // IWYU pragma: keep
#include "ast/pretty_print/stmt_printers.h" // IWYU pragma: keep
#include "ast/stmt/core.h"

static void print_indent(int level) {
    const char *indent_str = "  ";
    for(int i = 0; i < level; ++i) printf("%s", indent_str);
}

static const ExprPrinter expr_tipo_print[NUM_EXPR] = {
# define X(name) [ EXPR_##name ] = expr_##name##_print,
    LIST_OF_EXPRS
# undef X
};

void expr_pretty_print(const Expr *expr) {
    expr_pretty_print_with(expr, 0);
    printf("\n");
}

void expr_pretty_print_with(const Expr *expr, int level) {
    print_indent(level);
    if(expr == NULL) printf("NULL\n");
    else expr_tipo_print[expr->tipo](expr, level);
}

static const StmtPrinter stmt_tipo_print[NUM_STATEMENTS] = {
# define X(name) [ STMT_##name ] = stmt_##name##_print,
    LIST_OF_STATEMENTS
# undef X
};

void stmt_pretty_print(const Stmt *stmt) {
    stmt_pretty_print_with(stmt, 0);
}

void stmt_pretty_print_with(const Stmt *stmt, int level) {
    print_indent(level);
    if(stmt == NULL) printf("NULL\n");
    else stmt_tipo_print[stmt->tipo](stmt, level);
}
