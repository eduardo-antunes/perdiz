#pragma once

#include "symbols/core.h"

typedef struct expr Expr;
typedef struct lval Lvalue;
typedef struct lval_arena LvalueArena;

Lvalue *lval_sym_new(LvalueArena *arena, SymbolId sym);

Lvalue *lval_arr_position_new(LvalueArena *arena, Lvalue *arr, Expr *index);
