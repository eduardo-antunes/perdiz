#include "ast.h"
#include "ast/stmt.h"
#include "utils/ptr_vec.h"

#define ARENA_impl
#define ARENA_name   StmtArena
#define ARENA_type   Stmt
#define ARENA_(name) stmt_arena_##name
#include "data/arena.h"

Stmt *stmt_new(Ast *ast, TipoStmt tipo) {
    Stmt *s = stmt_arena_new(&ast->stmts);
    s->tipo = tipo;
    return s;
}

// Funções de inicialização ----------------------------------------------------

Stmt *stmt_block_new(Ast *ast, PtrVec *statements) {
    Stmt *s = stmt_new(ast, STMT_block);
    s->as.block.stmts = statements;
    s->as.block.scope = true;
    return s;
}

Stmt *stmt_block_noscope_new(Ast *ast, PtrVec *statements) {
    Stmt *s = stmt_new(ast, STMT_block);
    s->as.block.stmts = statements;
    s->as.block.scope = false;
    return s;
}

Stmt *stmt_seja_new(Ast *ast, Symbol sym, Expr *init_expr) {
    Stmt *s = stmt_new(ast, STMT_seja);
    s->as.seja.sym = sym;
    s->as.seja.expr = init_expr;
    return s;
}

Stmt *stmt_atrib_new(Ast *ast, Lval *lval, Expr *expr) {
    Stmt *s = stmt_new(ast, STMT_atrib);
    s->as.atrib.lval = lval;
    s->as.atrib.expr = expr;
    return s;
}

Stmt *stmt_se_new(Ast *ast, Expr *condition, Stmt *then_do,
    Stmt *else_do) {
    Stmt *s = stmt_new(ast, STMT_se);
    s->as.se.condition = condition;
    s->as.se.then_do = then_do;
    s->as.se.else_do = else_do;
    return s;
}

Stmt *stmt_caso_new(Ast *ast, Expr *condition, Stmt *then_do) {
    Stmt *s = stmt_new(ast, STMT_caso);
    s->as.caso.condition = condition;
    s->as.caso.then_do = then_do;
    return s;
}

Stmt *stmt_escolha_new(Ast *ast, Lval *controle, PtrVec *casos) {
    Stmt *s = stmt_new(ast, STMT_escolha);
    s->as.escolha.controle = controle;
    s->as.escolha.casos = casos;
    return s;
}

Stmt *stmt_enquanto_new(Ast *ast, Expr *condition, Stmt *body) {
    Stmt *s = stmt_new(ast, STMT_enquanto);
    s->as.enquanto.condition = condition;
    s->as.enquanto.body = body;
    return s;
}

Stmt *stmt_para_new(Ast *ast, Symbol controle, Expr *init,
        Expr *condition, Stmt *post, Stmt *body) {
    Stmt *s = stmt_new(ast, STMT_para);
    s->as.para.controle = controle;
    s->as.para.init = init;
    s->as.para.condition = condition;
    s->as.para.post = post;
    s->as.para.body = body;
    return s;
}

Stmt *stmt_para_pascal_new(Ast *ast, Symbol controle, Expr *start,
        Expr *end, Expr *passo, Stmt *body) {
    Stmt *s = stmt_new(ast, STMT_para_pascal);
    s->as.para_pascal.controle = controle;
    s->as.para_pascal.start = start;
    s->as.para_pascal.end = end;
    s->as.para_pascal.passo = passo;
    s->as.para_pascal.body = body;
    return s;
}

Stmt *stmt_para_cada_new(Ast *ast, Symbol iter_sym, Lval *collection,
        Stmt *body) {
    Stmt *s = stmt_new(ast, STMT_para_cada);
    s->as.para_cada.iter_sym = iter_sym;
    s->as.para_cada.collection = collection;
    s->as.para_cada.body = body;
    return s;
}

Stmt *stmt_pare_new(Ast *ast) {
    return stmt_new(ast, STMT_pare);
}

Stmt *stmt_continue_new(Ast *ast) {
    return stmt_new(ast, STMT_continue);
}

Stmt *stmt_retorne_new(Ast *ast, Expr *expr_retorno) {
    Stmt *s = stmt_new(ast, STMT_retorne);
    s->as.retorne = expr_retorno;
    return s;
}

Stmt *stmt_func_decl_new(Ast *ast, Symbol sym, Stmt *body) {
    Stmt *s = stmt_new(ast, STMT_func_decl);
    s->as.func_decl.sym = sym;
    s->as.func_decl.body = body;
    return s;
}

Stmt *stmt_func_call_new(Ast *ast, FunCall funcall) {
    Stmt *s = stmt_new(ast, STMT_func_call);
    s->as.func_call = funcall;
    return s;
}

Stmt *stmt_estrutura_new(Ast *ast, Symbol sym) {
    Stmt *s = stmt_new(ast, STMT_estrutura);
    s->as.estrutura = sym;
    return s;
}
