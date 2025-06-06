#pragma once

// Define a forma de representação geral utilizada para instruções na AST

#include <stddef.h>

#include "sym.h"
#include "utils/ptr_vec.h"

#include "ast/expr.h"
#include "ast/lval.h"

#define LIST_stmts \
    X(block)       \
    X(seja)        \
    X(atrib)       \
    X(se)          \
    X(caso)        \
    X(escolha)     \
    X(enquanto)    \
    X(para)        \
    X(para_pascal) \
    X(para_cada)   \
    X(chega)       \
    X(proximo)     \
    X(retorne)     \
    X(func_decl)   \
    X(func_call)   \
    X(estrutura)

typedef enum {
# define X(name) STMT_##name,
    LIST_stmts
    NUM_STATEMENTS
# undef X
} TipoStmt;

typedef struct stmt {
    union {
        struct {
            PtrVec *stmts;
            bool scope; // deve ser tratado como escopo na emissão de código
        } block;

        struct {
            Expr *expr;
            Symbol sym;
        } seja;
        struct {
            Lval *lval;
            Expr *expr;
        } atrib;

        struct {
            Expr *condition;
            struct stmt *then_do, *else_do;
        } se;
        struct {
            Expr *condition;
            struct stmt *then_do;
        } caso;
        struct {
            Lval *controle;
            PtrVec *casos;
        } escolha;

        struct {
            Expr *condition;
            struct stmt *body;
        } enquanto;
        struct {
            Expr *init, *condition;
            struct stmt *post, *body;
            Symbol controle;
        } para;
        struct {
            Expr *start, *end, *passo;
            struct stmt *body;
            Symbol controle;
        } para_pascal;
        struct {
            Lval *collection;
            struct stmt *body;
            Symbol iter_sym;
        } para_cada;

        Expr *retorne;
        struct {
            struct stmt *body;
            Symbol sym;
        } func_decl;
        FunCall func_call;

        Symbol estrutura;
    } as;
    TipoStmt tipo; // etiqueta de tipo
} Stmt;

#define ARENA_decl
#define ARENA_name   StmtArena
#define ARENA_type   Stmt
#define ARENA_(name) stmt_arena_##name
#include "data/arena.h"

// -----------------------------------------------------------------------------

typedef struct ast Ast;

Stmt *stmt_block_new(Ast *ast, PtrVec *statements);

Stmt *stmt_block_noscope_new(Ast *ast, PtrVec *statements);

Stmt *stmt_seja_new(Ast *ast, Symbol sym, Expr *init_expr);

Stmt *stmt_atrib_new(Ast *ast, Lval *lval, Expr *expr);

Stmt *stmt_se_new(Ast *ast, Expr *condition, Stmt *then_do, Stmt *else_do);

Stmt *stmt_caso_new(Ast *ast, Expr *condition, Stmt *then_do);

Stmt *stmt_escolha_new(Ast *ast, Lval *controle, PtrVec *casos);

Stmt *stmt_enquanto_new(Ast *ast, Expr *condition, Stmt *body);

Stmt *stmt_para_new(Ast *ast, Symbol controle, Expr *init,
        Expr *condition, Stmt *post, Stmt *body);

Stmt *stmt_para_pascal_new(Ast *ast, Symbol controle, Expr *start,
        Expr *end, Expr *passo, Stmt *body);

Stmt *stmt_para_cada_new(Ast *ast, Symbol iter_sym, Lval *collection,
        Stmt *body);

Stmt *stmt_chega_new(Ast *ast);

Stmt *stmt_proximo_new(Ast *ast);

Stmt *stmt_retorne_new(Ast *ast, Expr *expr_retorno);

Stmt *stmt_func_decl_new(Ast *ast, Symbol sym, Stmt *body);

Stmt *stmt_func_call_new(Ast *ast, FunCall funcall);

Stmt *stmt_estrutura_new(Ast *ast, Symbol sym);
