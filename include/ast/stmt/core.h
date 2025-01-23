#pragma once

// Define a forma de representação geral utilizada para instruções na AST

#include "utils/vec.h"
#include "symbols/core.h"
#include "ast/expr/core.h"
#include "ast/lval/core.h"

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
    X(proximo)

typedef enum {
# define X(name) STMT_##name,
    LIST_OF_STATEMENTS
# undef X
   NUM_STATEMENTS,
} TipoStmt;

typedef struct stmt Stmt;
struct stmt {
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
            Stmt *then_do, *else_do;
        } se;
        struct {
            Expr *condition;
            Stmt *then_do;
        } caso;
        struct {
            Lval *controle;
            GenericVec *casos;
        } escolha;
        struct {
            Expr *condition;
            Stmt *body;
        } enquanto;
        struct {
            Expr *init, *condition;
            Stmt *post, *body;
            SymbolId controle;
        } para;
        struct {
            Expr *start, *end, *passo;
            Stmt *body;
            SymbolId controle;
        } para_pascal;
        struct {
            Expr *collection;
            Stmt *body;
            SymbolId iter_sym;
        } para_cada;
    } as;
    TipoStmt tipo; // etiqueta de tipo
};
