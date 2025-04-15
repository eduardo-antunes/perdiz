#pragma once

// Define a forma de representação geral utilizada para instruções na AST

#include <stddef.h>

#include "sym/core.h"
#include "generic_vec.h"

#include "ast/expr.h"
#include "ast/lval.h"

#define LIST_OF_STATEMENTS \
    X(block)               \
    X(seja)                \
    X(atrib)               \
    X(se)                  \
    X(caso)                \
    X(escolha)             \
    X(enquanto)            \
    X(para)                \
    X(para_pascal)         \
    X(para_cada)           \
    X(chega)               \
    X(proximo)             \
    X(retorne)             \
    X(func_decl)           \
    X(func_call)           \
    X(estrutura)

typedef enum {
# define X(name) STMT_##name,
    LIST_OF_STATEMENTS
    NUM_STATEMENTS
# undef X
} TipoStmt;

typedef struct stmt {
    union {
        GenericVec *block;

        struct {
            Expr *expr;
            SymbolId sym;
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
            GenericVec *casos;
        } escolha;

        struct {
            Expr *condition;
            struct stmt *body;
        } enquanto;

        struct {
            Expr *init, *condition;
            struct stmt *post, *body;
            SymbolId controle;
        } para;

        struct {
            Expr *start, *end, *passo;
            struct stmt *body;
            SymbolId controle;
        } para_pascal;

        struct {
            Expr *collection;
            struct stmt *body;
            SymbolId iter_sym;
        } para_cada;

        Expr *retorne;

        struct {
            struct stmt *body;
            SymbolId sym;
        } func_decl;

        FunCall func_call;

        SymbolId estrutura;

    } as;
    TipoStmt tipo; // etiqueta de tipo
} Stmt;

// Alocador de instruções ------------------------------------------------------

typedef struct {
    struct stmt_region *first, *last;
    size_t total_capacity;
} StmtArena;

void stmt_arena_init(StmtArena *a);

void stmt_arena_free(StmtArena *a);

// Funções para alocação de instruções específicas -----------------------------

typedef struct ast Ast;

Stmt *stmt_block_new(Ast *ast, GenericVec *statements);

Stmt *stmt_seja_new(Ast *ast, SymbolId sym, Expr *init_expr);

Stmt *stmt_atrib_new(Ast *ast, Lval *lval, Expr *expr);

Stmt *stmt_se_new(Ast *ast, Expr *condition, Stmt *then_do, Stmt *else_do);

Stmt *stmt_caso_new(Ast *ast, Expr *condition, Stmt *then_do);

Stmt *stmt_escolha_new(Ast *ast, Lval *controle, GenericVec *casos);

Stmt *stmt_enquanto_new(Ast *ast, Expr *condition, Stmt *body);

Stmt *stmt_enquanto_new(Ast *ast, Expr *condition, Stmt *body);

Stmt *stmt_para_new(Ast *ast, SymbolId controle, Expr *init,
        Expr *condition, Stmt *post, Stmt *body);

Stmt *stmt_para_pascal_new(Ast *ast, SymbolId controle, Expr *start,
        Expr *end, Expr *passo, Stmt *body);

Stmt *stmt_para_cada_new(Ast *ast, SymbolId iter_sym, Expr *collection,
        Stmt *body);

Stmt *stmt_chega_new(Ast *ast);

Stmt *stmt_proximo_new(Ast *ast);

Stmt *stmt_retorne_new(Ast *ast, Expr *expr_retorno);

Stmt *stmt_func_decl_new(Ast *ast, SymbolId sym, Stmt *body);

Stmt *stmt_func_call_new(Ast *ast, FunCall funcall);

Stmt *stmt_estrutura_new(Ast *ast, SymbolId sym);
