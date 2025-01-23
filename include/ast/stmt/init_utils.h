#pragma once

// Define funções utilitárias para a alocação de tipos específicos de
// instruções em uma arena específica ("utilitários de inicialização")

#include "utils/vec.h"
#include "symbols/core.h"
#include "ast/expr/core.h"
#include "ast/lval/core.h"

#include "ast/stmt/core.h"
#include "ast/stmt/arena.h"

Stmt *stmt_block_new(StmtArena *arena, GenericVec *statements);

Stmt *stmt_seja_new(StmtArena *arena, SymbolId sym, Expr *init_expr);

Stmt *stmt_atrib_new(StmtArena *arena, Lval *lval, Expr *expr);

Stmt *stmt_se_new(StmtArena *arena, Expr *condition, Stmt *then_do, Stmt *else_do);

Stmt *stmt_caso_new(StmtArena *arena, Expr *condition, Stmt *then_do);

Stmt *stmt_escolha_new(StmtArena *arena, Lval *controle, GenericVec *casos);

Stmt *stmt_enquanto_new(StmtArena *arena, Expr *condition, Stmt *body);

Stmt *stmt_chega_new(StmtArena *arena);

Stmt *stmt_proximo_new(StmtArena *arena);

Stmt *stmt_enquanto_new(StmtArena *arena, Expr *condition, Stmt *body);

Stmt *stmt_para_new(StmtArena *arena, SymbolId controle, Expr *init,
        Expr *condition, Stmt *post, Stmt *body);

Stmt *stmt_para_pascal_new(StmtArena *arena, SymbolId controle, Expr *start,
        Expr *end, Expr *passo, Stmt *body);

Stmt *stmt_para_cada_new(StmtArena *arena, SymbolId iter_sym, Expr *collection,
        Stmt *body);
