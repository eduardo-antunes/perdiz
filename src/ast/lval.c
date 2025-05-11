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

Lval *lval_symbol_new(Ast *ast, Symbol sym) {
    Lval *val = lval_new(ast, LVAL_symbol);
    val->as.sym = sym;
    return val;
}

Lval *lval_arr_position_new(Ast *ast, Lval *arr, Expr *index) {
    Lval *val = lval_new(ast, LVAL_arr_position);
    val->as.arr_position.arr = arr;
    val->as.arr_position.index = index;
    return val;
}

Lval *lval_field_access_new(Ast *ast, Lval *estrutura, Tipo estrut_tipo,
        Field f) {
    Lval *val = lval_new(ast, LVAL_field_access);
    val->as.field_access.estrutura = estrutura;
    val->as.field_access.estrut_tipo = estrut_tipo;
    val->as.field_access.field = f;
    return val;
}
