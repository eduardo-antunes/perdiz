#pragma once

// Define funções utilitárias para a alocação de tipos específicos de
// instruções em uma arena específica. Bem conveniente

#include <stddef.h>

#include "utils/vec.h"
#include "symbols/core.h"

typedef struct expr Expr;
typedef struct lval Lval;
typedef struct stmt Stmt;
typedef struct stmt_arena StmtArena;

Stmt *stmt_block_new(StmtArena *arena, GenericVec *statements);

Stmt *stmt_seja_new(StmtArena *arena, SymbolId sym, Expr *init_expr);

Stmt *stmt_atrib_new(StmtArena *arena, Lval *lval, Expr *expr);

Stmt *stmt_se_new(StmtArena *arena, Expr *condition, Stmt *then_do,
    Stmt *else_do);

Stmt *stmt_caso_new(StmtArena *arena, Expr *condition, Stmt *then_do);

Stmt *stmt_escolha_new(StmtArena *arena, Lval *controle, GenericVec *casos);

Stmt *stmt_enquanto_new(StmtArena *arena, Expr *condition, Stmt *body);

Stmt *stmt_chega_new(StmtArena *arena);

Stmt *stmt_proximo_new(StmtArena *arena);
