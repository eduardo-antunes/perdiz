#include "utils/vec.h"
#include "symbols/core.h"

#include "ast/expr/core.h"
#include "ast/stmt/core.h"
#include "ast/stmt/arena.h"

// Aloca uma instrução genérica e inicializa seus atributos básicos
static Stmt *stmt_new(StmtArena *stmt_arena, TipoStmt tipo) {
    Stmt *s = stmt_arena_new(stmt_arena);
    s->tipo = tipo;
    return s;
}

Stmt *stmt_block_new(StmtArena *stmt_arena, GenericVec *statements) {
    Stmt *s = stmt_new(stmt_arena, STMT_block);
    s->as.block = statements;
    return s;
}

Stmt *stmt_seja_new(StmtArena *stmt_arena, SymbolId sym, Expr *init_expr) {
    Stmt *s = stmt_new(stmt_arena, STMT_seja);
    s->as.seja.sym = sym;
    s->as.seja.expr = init_expr;
    return s;
}

Stmt *stmt_atrib_new(StmtArena *stmt_arena, SymbolId sym, Expr *expr) {
    Stmt *s = stmt_new(stmt_arena, STMT_atrib);
    s->as.atrib.sym = sym;
    s->as.atrib.expr = expr;
    return s;
}

Stmt *stmt_se_new(StmtArena *stmt_arena, Expr *condition, Stmt *then_do,
    Stmt *else_do) {
    Stmt *s = stmt_new(stmt_arena, STMT_se);
    s->as.se.condition = condition;
    s->as.se.then_do = then_do;
    s->as.se.else_do = else_do;
    return s;
}

Stmt *stmt_escolha_new(StmtArena *stmt_arena, SymbolId controle,
    GenericVec *casos) {
    Stmt *s = stmt_new(stmt_arena, STMT_escolha);
    s->as.escolha.controle = controle;
    s->as.escolha.casos = casos;
    return s;
}

Stmt *stmt_caso_new(StmtArena *stmt_arena, Expr *condition, Stmt *then_do) {
    Stmt *s = stmt_new(stmt_arena, STMT_caso);
    s->as.caso.condition = condition;
    s->as.caso.then_do = then_do;
    return s;
}
