#include "utils/vec.h"
#include "symbols/core.h"

#include "ast/expr/core.h"
#include "ast/lval/core.h"

#include "ast/stmt/core.h"
#include "ast/stmt/arena.h"

// Aloca uma instrução genérica e inicializa seus atributos básicos
static Stmt *stmt_new(StmtArena *arena, TipoStmt tipo) {
    Stmt *s = stmt_arena_new(arena);
    s->tipo = tipo;
    return s;
}

Stmt *stmt_block_new(StmtArena *arena, GenericVec *statements) {
    Stmt *s = stmt_new(arena, STMT_block);
    s->as.block = statements;
    return s;
}

Stmt *stmt_seja_new(StmtArena *arena, SymbolId sym, Expr *init_expr) {
    Stmt *s = stmt_new(arena, STMT_seja);
    s->as.seja.sym = sym;
    s->as.seja.expr = init_expr;
    return s;
}

Stmt *stmt_atrib_new(StmtArena *arena, Lval *lval, Expr *expr) {
    Stmt *s = stmt_new(arena, STMT_atrib);
    s->as.atrib.lval = lval;
    s->as.atrib.expr = expr;
    return s;
}

Stmt *stmt_se_new(StmtArena *arena, Expr *condition, Stmt *then_do,
    Stmt *else_do) {
    Stmt *s = stmt_new(arena, STMT_se);
    s->as.se.condition = condition;
    s->as.se.then_do = then_do;
    s->as.se.else_do = else_do;
    return s;
}

Stmt *stmt_caso_new(StmtArena *arena, Expr *condition, Stmt *then_do) {
    Stmt *s = stmt_new(arena, STMT_caso);
    s->as.caso.condition = condition;
    s->as.caso.then_do = then_do;
    return s;
}

Stmt *stmt_escolha_new(StmtArena *arena, Lval *controle, GenericVec *casos) {
    Stmt *s = stmt_new(arena, STMT_escolha);
    s->as.escolha.controle = controle;
    s->as.escolha.casos = casos;
    return s;
}

Stmt *stmt_enquanto_new(StmtArena *arena, Expr *condition, Stmt *body) {
    Stmt *s = stmt_new(arena, STMT_enquanto);
    s->as.enquanto.condition = condition;
    s->as.enquanto.body = body;
    return s;
}

Stmt *stmt_chega_new(StmtArena *arena) {
    return stmt_new(arena, STMT_chega);
}

Stmt *stmt_proximo_new(StmtArena *arena) {
    return stmt_new(arena, STMT_proximo);
}

Stmt *stmt_para_new(StmtArena *arena, SymbolId controle, Expr *init,
        Expr *condition, Stmt *post, Stmt *body) {
    Stmt *s = stmt_new(arena, STMT_para);
    s->as.para.controle = controle;
    s->as.para.init = init;
    s->as.para.condition = condition;
    s->as.para.post = post;
    s->as.para.body = body;
    return s;
}

Stmt *stmt_para_pascal_new(StmtArena *arena, SymbolId controle, Expr *start,
        Expr *end, Expr *passo, Stmt *body) {
    Stmt *s = stmt_new(arena, STMT_para_pascal);
    s->as.para_pascal.controle = controle;
    s->as.para_pascal.start = start;
    s->as.para_pascal.end = end;
    s->as.para_pascal.passo = passo;
    s->as.para_pascal.body = body;
    return s;
}

Stmt *stmt_para_cada_new(StmtArena *arena, SymbolId iter_sym, Expr *collection,
        Stmt *body) {
    Stmt *s = stmt_new(arena, STMT_para_cada);
    s->as.para_cada.iter_sym = iter_sym;
    s->as.para_cada.collection = collection;
    s->as.para_cada.body = body;
    return s;
}
