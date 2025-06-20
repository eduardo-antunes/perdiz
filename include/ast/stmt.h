#pragma once

// Define a forma de representação geral utilizada para instruções na AST

#include <stddef.h>

#include "sym.h"
#include "ast/expr.h"
#include "ast/lval.h"
#include "utils/ptr_vec.h"

#define LIST_stmts \
    X(block)       \
    X(seja)        \
    X(atrib)       \
    X(se_senao)    \
    X(escolha)     \
    X(caso)        \
    X(enquanto)    \
    X(para)        \
    X(para_pascal) \
    X(para_cada)   \
    X(pare)        \
    X(continue)    \
    X(retorne)     \
    X(func_decl)   \
    X(func)        \
    X(estrut)

typedef enum {
# define X(name) STMT_##name,
    LIST_stmts
    NUM_STATEMENTS
# undef X
} TipoStmt;

typedef struct stmt Stmt;
struct stmt {
    union {
        struct { PtrVec *stmts; bool scope; } block;

        struct { Expr *expr; Symbol sym; } seja;
        struct { Lval *lval; Expr *expr; } atrib;

        struct { Expr *cond; Stmt *se, *senao; } se_senao;
        struct { Lval *lval; PtrVec *casos; Stmt *padrao; } escolha;
        struct { Expr *cond; Stmt *body; } caso;

        struct { Expr *cond; Stmt *body; } enquanto;
        struct { Expr *init, *cond; Stmt *post, *body; Symbol i; } para;
        struct { Expr *start, *end, *passo; Stmt *body; Symbol i; } para_pascal;
        struct { Lval *lval; Stmt *body; Symbol i; } para_cada;

        Expr *retorne;
        struct { Stmt *body; Symbol sym; } func_decl;
        Symbol estrut;
        Call func;
    } as;
    TipoStmt tipo; // etiqueta de tipo
};

#define ARENA_decl
#define ARENA_name   StmtArena
#define ARENA_type   Stmt
#define ARENA_(name) stmt_arena_##name
#include "data/arena.h"

// -----------------------------------------------------------------------------

typedef struct ast Ast;

Stmt *stmt_block_new(Ast *ast, PtrVec *statements);

Stmt *stmt_block_noscope_new(Ast *ast, PtrVec *statements);

Stmt *stmt_seja_new(Ast *ast, Symbol sym, Expr *expr);

Stmt *stmt_atrib_new(Ast *ast, Lval *lval, Expr *expr);

Stmt *stmt_se_senao_new(Ast *ast, Expr *cond, Stmt *se, Stmt *senao);

Stmt *stmt_caso_new(Ast *ast, Expr *cond, Stmt *body);

Stmt *stmt_escolha_new(Ast *ast, Lval *controle, PtrVec *casos, Stmt *padrao);

Stmt *stmt_enquanto_new(Ast *ast, Expr *cond, Stmt *body);

Stmt *stmt_para_new(Ast *ast, Symbol i, Expr *init,
        Expr *cond, Stmt *post, Stmt *body);

Stmt *stmt_para_pascal_new(Ast *ast, Symbol i, Expr *start,
        Expr *end, Expr *passo, Stmt *body);

Stmt *stmt_para_cada_new(Ast *ast, Symbol i, Lval *lval, Stmt *body);

Stmt *stmt_pare_new(Ast *ast);
Stmt *stmt_continue_new(Ast *ast);

Stmt *stmt_retorne_new(Ast *ast, Expr *expr_retorno);

Stmt *stmt_func_decl_new(Ast *ast, Symbol sym, Stmt *body);

Stmt *stmt_func_new(Ast *ast, Call call);

Stmt *stmt_estrut_new(Ast *ast, Symbol sym);
