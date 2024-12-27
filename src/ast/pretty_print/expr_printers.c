#include <stddef.h>
#include "colors.h"
#include "operators.h"
#include "strings/core.h"

#include "ast/expr/core.h"
#include "ast/expr/kinds.h"

#include "ast/pretty_print/core.h"
#include "ast/pretty_print/expr_printers.h"

void expr_inteiro_print(const Expr *expr, int level) {
    printf("%" PRId64 "\n", expr->as.inteiro);
}

void expr_real_print(const Expr *expr, int level) {
    printf("%g\n", expr->as.real);
}

void expr_logico_print(const Expr *expr, int level) {
    printf("%s\n", expr->as.logico ? "verdadeiro" : "falso");
}

void expr_texto_print(const Expr *expr, int level) {
    const StringView *str = expr->as.texto;
    if(str != NULL) printf("\"" STR_VIEW_FMT "\"\n", STR_VIEW_ARG(*str));
    else printf("<string-nula>\n");
}

void expr_sym_print(const Expr *expr, int level) {
    if(expr->as.sym != NO_SYMBOL) printf("$" SYM_FMT "\n", expr->as.sym);
    else printf("<símbolo-nulo>\n");
}

void expr_vetor_print(const Expr *expr, int level) {
    printf("%svetor:%s\n", BLUE, RESET);
    for(size_t i = 0; i < expr->as.vetor.num_items; ++i)
        expr_pretty_print_with(expr->as.vetor.items[i], level + 1);
}

void expr_unaria_print(const Expr *expr, int level) {
    print_color(BLUE, "%s:\n", unop_text[expr->as.unaria.op]);
    expr_pretty_print_with(expr->as.unaria.rhs, level + 1);
}

void expr_binaria_print(const Expr *expr, int level) {
    print_color(BLUE, "%s:\n", binop_text[expr->as.binaria.op]);
    expr_pretty_print_with(expr->as.binaria.lhs, level + 1);
    expr_pretty_print_with(expr->as.binaria.rhs, level + 1);
}
