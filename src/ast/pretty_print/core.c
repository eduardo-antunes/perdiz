#include <stdio.h>
#include <inttypes.h>

#include "ast/expr/core.h"
#include "ast/pretty_print/core.h"
#include "ast/pretty_print/printers.h" // IWYU pragma: keep

static const ExprPrinter expr_tipo_print[NUM_EXPR] = {
# define X(name) [ EXPR_##name ] = expr_##name##_print,
    LIST_OF_EXPRS
# undef X
};

void expr_pretty_print(const Expr *expr) {
    expr_pretty_print_with(expr, 0);
}

static void print_indent(int level) {
    const char *indent_str = "  ";
    for(int i = 0; i < level; ++i) printf("%s", indent_str);
}

void expr_pretty_print_with(const Expr *expr, int level) {
    print_indent(level);
    if(expr == NULL) printf("NULL\n");
    else expr_tipo_print[expr->tipo](expr, level);
}
