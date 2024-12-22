#include "ast/pretty_print/printers.h"
#include "colors.h"

#include "ast/expr/core.h"
#include "ast/expr/extra.h"
#include "ast/pretty_print/core.h"
#include <stddef.h>

// Representações textuais dos operadores unários
static const char *unop_text[NUM_UNOP] = {
    [ UNOP_mais    ] = "mais",
    [ UNOP_menos   ] = "menos",
    [ UNOP_negacao ] = "negação",
};

// Representações textuais dos operadores binários
static const char *binop_text[NUM_BINOP] = {
    [ BINOP_soma           ] = "soma",
    [ BINOP_subtrai        ] = "subtração",
    [ BINOP_multiplica     ] = "produto",
    [ BINOP_divide         ] = "divisão",
    [ BINOP_divide_inteiro ] = "divisão-inteira",
    [ BINOP_menor          ] = "menor-que",
    [ BINOP_maior          ] = "maior-que",
    [ BINOP_igual          ] = "igual-a",
    [ BINOP_menor_igual    ] = "menor-igual",
    [ BINOP_maior_igual    ] = "maior-igual",
    [ BINOP_diferente      ] = "diferente",
    [ BINOP_disj           ] = "disjunção",
    [ BINOP_conj           ] = "conjunção",
};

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
    printf("\"" STR_VIEW_FMT "\"\n", STR_VIEW_ARG(*expr->as.texto));
}

void expr_sym_print(const Expr *expr, int level) {
    if(expr->as.sym != NO_SYMBOL) printf("$" SYM_FMT "\n", expr->as.sym);
    else printf("$null\n");
}

void expr_vetor_print(const Expr *expr, int level) {
    printf("vetor:\n");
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
