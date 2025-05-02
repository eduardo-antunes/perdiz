#include <stdio.h>

#include "ast/lval.h"
#include "string/repo.h"
#include "ast/expr.h"
#include "mod.h"
#include "string/view.h"
#include "tipos.h"
#include "ast/core.h"
#include "sym/core.h"
#include "codegen_c.h"

int main() {
    FILE *out = fopen("out.c", "w");
    if(out == NULL) return 1;

    StringRepo repo; string_repo_init(&repo);
    TipoArena tipos; tipo_arena_init(&tipos);
    SymTable sym;    st_init(&sym);
    Ast ast;         ast_init(&ast);

    // Construção de um módulo manualmente
    StringView name = string_repo_get(&repo, sv_from("x"));
    SymbolId x = st_push_var(&sym, name, tipo_simples_new(TIPO_inteiro));

    Lval *l1 = lval_symbol_new(&ast, x);
    Expr *e1 = expr_ref_new(&ast, l1);
    Expr *e2 = expr_real_new(&ast, 5.0);
    Expr *e3 = expr_binaria_new(&ast, e1, BINOP_mul, e2);
    ast.program = (Stmt*) e3;

    Mod test_mod;
    mod_init(&test_mod, tipos, sym, ast);
    codegen_c(test_mod, out);
    fclose(out);
    return 0;
}
