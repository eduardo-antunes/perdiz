#include "symbols/core.h"

#include "ast/expr/core.h"
#include "ast/stmt/core.h"
#include "ast/stmt/arena.h"

// Aloca uma instrução genérica e inicializa seus atributos básicos
static Stmt *stmt_new(StmtArena *stmt_arena, TipoStmt tipo) {
    Stmt *s = stmt_arena_get_new(stmt_arena);
    s->tipo = tipo;
    return s;
}

Stmt *stmt_block_new(StmtArena *stmt_arena, Stmt **statements, size_t num_stmts) {
    Stmt *s = stmt_new(stmt_arena, STMT_block);
    s->as.block.statements = statements;
    s->as.block.num_stmts = num_stmts;
    return s;
}

Stmt *stmt_seja_new(StmtArena *stmt_arena, SymbolId sym, Expr *init_expr) {
    Stmt *s = stmt_new(stmt_arena, STMT_seja);
    s->as.seja.sym = sym;
    s->as.seja.init_expr = init_expr;
    return s;
}
