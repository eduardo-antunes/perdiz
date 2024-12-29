#pragma once

// Define funções utilitárias para a alocação de tipos específicos de
// instruções em uma arena específica. Bem conveniente

#include <stddef.h>
#include "symbols/core.h"

typedef struct stmt Stmt;
typedef struct expr Expr;
typedef struct stmt_arena StmtArena;

Stmt *stmt_block_new(StmtArena *stmt_arena);

Stmt *stmt_seja_new(StmtArena *stmt_arena, SymbolId sym, Expr *init_expr);

Stmt *stmt_atrib_new(StmtArena *stmt_arena, SymbolId sym, Expr *expr);

Stmt *stmt_se_new(StmtArena *stmt_arena, Expr *condition, Stmt *then_do,
    Stmt *else_do);
