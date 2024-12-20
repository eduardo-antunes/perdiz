#include <stdio.h>
#include <inttypes.h>

#include "ast/expr/core.h"
#include "ast/pretty_print.h"

#include "colors.h"
#include "strings/core.h"

static const char *indent_str = "  ";

// Representações textuais dos operadores unários
static const char *unop_text[NUM_UNOP] = {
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

// Impressores de expressões concretas -----------------------------------------

static void expr_pretty_print_with(const Expr *expr, int indent_level);

typedef void (*ExprPrinter)(const Expr *, int); // assinatura

static void expr_inteiro_print(const Expr *expr, int level) {
    printf("%" PRId64 "\n", expr->as.inteiro);
}

static void expr_real_print(const Expr *expr, int level) {
    printf("%g\n", expr->as.real);
}

static void expr_logico_print(const Expr *expr, int level) {
    printf("%s\n", expr->as.logico ? "verdadeiro" : "falso");
}

static void expr_texto_print(const Expr *expr, int level) {
    printf("%s\"" STR_VIEW_FMT "\"%s", GREEN,
            STR_VIEW_ARG(*expr->as.texto), RESET);
}

static void expr_unaria_print(const Expr *expr, int level) {
    print_color(BLUE, "%s:\n", unop_text[expr->as.unaria.op]);
    expr_pretty_print_with(expr->as.unaria.rhs, level + 1);
}

static void expr_binaria_print(const Expr *expr, int level) {
    print_color(BLUE, "%s:\n", binop_text[expr->as.binaria.op]);
    expr_pretty_print_with(expr->as.binaria.lhs, level + 1);
    expr_pretty_print_with(expr->as.binaria.rhs, level + 1);
}

static const ExprPrinter expr_tipo_print[NUM_EXPR] = {
    [ EXPR_inteiro ] = expr_inteiro_print,
    [ EXPR_real    ] = expr_real_print,
    [ EXPR_logico  ] = expr_logico_print,
    [ EXPR_texto   ] = expr_texto_print,
    [ EXPR_unaria  ] = expr_unaria_print,
    [ EXPR_binaria ] = expr_binaria_print,
};

// Interface pública -----------------------------------------------------------

void expr_pretty_print(const Expr *expr) {
    expr_pretty_print_with(expr, 0);
}

static void expr_pretty_print_with(const Expr *expr, int indent_level) {
    for(int i = 0; i < indent_level; ++i) printf("%s", indent_str);
    expr_tipo_print[expr->tipo](expr, indent_level);
}
