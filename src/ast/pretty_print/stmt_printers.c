#include <stddef.h>
#include "colors.h"

#include "ast/stmt/core.h"
#include "ast/pretty_print/core.h"
#include "ast/pretty_print/stmt_printers.h"

void stmt_block_print(const Stmt *stmt, int level) {
    for(size_t i = 0; i < stmt->as.block->count; ++i)
        stmt_pretty_print_with((Stmt *) stmt->as.block->contents[i], level);
}

void stmt_seja_print(const Stmt *stmt, int level) {
    printf("%sseja%s $" SYM_FMT "%s:%s\n", BLUE, RESET,
            stmt->as.seja.sym, BLUE, RESET);
    expr_pretty_print_with(stmt->as.seja.init_expr, level + 1);
}

void stmt_atrib_print(const Stmt *stmt, int level) {
    printf("%satribui%s $" SYM_FMT "%s:%s\n", BLUE, RESET,
            stmt->as.atrib.sym, BLUE, RESET);
    expr_pretty_print_with(stmt->as.atrib.expr, level + 1);
}
