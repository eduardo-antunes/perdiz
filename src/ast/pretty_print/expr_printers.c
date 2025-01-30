#include <stddef.h>
#include <inttypes.h>

#include "ansi.h"
#include "unicode.h"
#include "operators.h"
#include "strings/view.h"

#include "ast/expr/core.h"
#include "ast/pretty_print.h"

void expr_inteiro_print(const Expr *expr, int n) {
    printf("%" PRId64 "\n", expr->as.inteiro);
}

void expr_real_print(const Expr *expr, int n) {
    printf("%g\n", expr->as.real);
}

void expr_logico_print(const Expr *expr, int n) {
    printf("%s\n", expr->as.logico ? "verdadeiro" : "falso");
}

void expr_texto_print(const Expr *expr, int n) {
    StringView str = expr->as.texto;
    if(str.text != NULL) printf("\"" STR_VIEW_FMT "\"\n", STR_VIEW_ARG(str));
    else printf("<string-nula>\n");
}

void expr_carac_print(const Expr *expr, int n) {
    char enc[5];
    unicode_encode_utf8(expr->as.carac, enc);
    printf("'%s'\n", enc);
}

void expr_ref_print(const Expr *expr, int n) {
    lval_pretty_print_with(expr->as.ref, n);
}

void expr_vetor_print(const Expr *expr, int n) {
    if(expr->as.vetor->count == 0) {
        printf("vetor-vazio\n");
        return;
    }
    printf(COLOR_ast "vetor:\n" COLOR_reset);
    for(size_t i = 0; i < expr->as.vetor->count; ++i)
        expr_pretty_print_with((Expr *) expr->as.vetor->contents[i], n + 1);
}

void expr_unaria_print(const Expr *expr, int n) {
    printf(COLOR_ast "%s:\n" COLOR_reset, unop_text[expr->as.unaria.op]);
    expr_pretty_print_with(expr->as.unaria.rhs, n + 1);
}

void expr_binaria_print(const Expr *expr, int n) {
    printf(COLOR_ast "%s:\n" COLOR_reset, binop_text[expr->as.binaria.op]);
    expr_pretty_print_with(expr->as.binaria.lhs, n + 1);
    expr_pretty_print_with(expr->as.binaria.rhs, n + 1);
}
