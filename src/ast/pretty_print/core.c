#include <stdio.h>

#include "ast/stmt/core.h"
#include "ast/expr/core.h"
#include "ast/pretty_print.h"

typedef void (*ExprPrinter)(const Expr *expr, int n);
typedef void (*LvalPrinter)(const Lval *lval, int n);
typedef void (*StmtPrinter)(const Stmt *stmt, int n);

static const ExprPrinter expr_tipo_print[NUM_EXPR] = {
# define X(name) [ EXPR_##name ] = expr_##name##_print,
    LIST_OF_EXPRS
# undef X
};

static const LvalPrinter lval_tipo_print[NUM_LVAL] = {
# define X(name) [ LVAL_##name ] = lval_##name##_print,
    LIST_OF_LVALUES
# undef X
};

static const StmtPrinter stmt_tipo_print[NUM_STATEMENTS] = {
# define X(name) [ STMT_##name ] = stmt_##name##_print,
    LIST_OF_STATEMENTS
# undef X
};

static void print_indent(int n) {
    static const char *indent_str = "  ";
    for(int i = 0; i < n; ++i) printf("%s", indent_str);
}

void expr_pretty_print_with(const Expr *expr, int n) {
    if(expr != NULL) {
        if(expr->tipo != EXPR_ref) print_indent(n);
        expr_tipo_print[expr->tipo](expr, n);
    }
}

void lval_pretty_print_with(const Lval *lval, int n) {
    if(lval != NULL) {
        print_indent(n);
        lval_tipo_print[lval->tipo](lval, n);
    }
}

void stmt_pretty_print_with(const Stmt *stmt, int n) {
    if(stmt != NULL) {
        print_indent(n);
        stmt_tipo_print[stmt->tipo](stmt, n);
    }
}

void stmt_pretty_print(const Stmt *stmt) {
    stmt_pretty_print_with(stmt, 0);
}
