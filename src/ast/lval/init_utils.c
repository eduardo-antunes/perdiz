#include "symbols/core.h"

#include "ast/expr/core.h"
#include "ast/lval/core.h"
#include "ast/lval/arena.h"

// Aloca um lvalue genérico na arena e inicializa seus atributos básicos
static Lval *lval_new(LvalArena *arena, TipoLvalue tipo) {
    Lval *lval = lval_arena_new(arena);
    lval->tipo = tipo;
    return lval;
}

Lval *lval_sym_new(LvalArena *arena, SymbolId sym) {
    Lval *lval = lval_new(arena, LVAL_sym);
    lval->as.sym = sym;
    return lval;
}

Lval *lval_arr_position_new(LvalArena *arena, Lval *arr, Expr *index) {
    Lval *lval = lval_new(arena, LVAL_arr_position);
    lval->as.arr_position.arr = arr;
    lval->as.arr_position.index = index;
    return lval;
}
