#include <stddef.h>

#include "ansi.h"
#include "symbols/core.h"

#include "ast/lval/core.h"
#include "ast/pretty_print.h"

void lval_sym_print(const Lval *lval, int n) {
    if(lval->as.sym == NO_SYMBOL) printf("$-1\n");
    else printf("$" SYM_FMT "\n", lval->as.sym);
}

void lval_arr_position_print(const Lval *lval, int n) {
    printf(COLOR_ast "acesso-vetor:\n" COLOR_reset);
    lval_pretty_print_with(lval->as.arr_position.arr, n + 1);
    expr_pretty_print_with(lval->as.arr_position.index, n + 1);
}
