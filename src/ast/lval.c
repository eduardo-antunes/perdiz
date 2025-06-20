#include <stddef.h>

#include "ast.h"
#include "sym.h"
#include "ast/lval.h"
#include "tipos/fields.h"

#define ARENA_impl
#define ARENA_name   LvalArena
#define ARENA_type   Lval
#define ARENA_(name) lval_arena_##name
#include "data/arena.h"

Lval *lval_new(Ast *ast, TipoLval tipo) {
    Lval *val = lval_arena_new(&ast->lvals);
    val->tipo = tipo;
    return val;
}

// -----------------------------------------------------------------------------

Lval *lval_sym_new(Ast *ast, Symbol sym) {
    Lval *val = lval_new(ast, LVAL_sym);
    val->as.sym = sym;
    return val;
}

Lval *lval_arr_new(Ast *ast, Lval *arr, Expr *index) {
    Lval *val = lval_new(ast, LVAL_arr);
    val->as.arr.base = arr;
    val->as.arr.index = index;
    return val;
}

Lval *lval_estrut_new(Ast *ast, Lval *estrutura, Field f) {
    Lval *val = lval_new(ast, LVAL_estrut);
    val->as.estrut.base = estrutura;
    val->as.estrut.field = f;
    return val;
}
