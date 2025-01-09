#pragma once

// Define a forma de representação geral utilizada para instruções na AST

#include "utils/vec.h"
#include "symbols/core.h"
#include "ast/expr/core.h"

#define LIST_OF_STATEMENTS \
    X(block)               \
    X(seja)                \
    X(atrib)               \
    X(se)                  \
    X(caso)                \
    X(escolha)

typedef enum {
# define X(name) STMT_##name,
    LIST_OF_STATEMENTS
# undef X
   NUM_STATEMENTS,
} TipoStmt;

typedef struct {
    Expr *expr;
    SymbolId sym;
} StmtSym;

typedef struct {
    Expr *condition;
    struct stmt *then_do, *else_do;
} StmtSe;

typedef struct {
    Expr *condition;
    struct stmt *then_do;
} StmtCaso; // caso individual

typedef struct {
    SymbolId controle;
    GenericVec *casos;
} StmtEscolha;

typedef struct stmt {
    union {
        GenericVec *block;   // ponteiros para Stmt
        StmtSym seja, atrib;
        StmtSe se;
        StmtEscolha escolha;
        StmtCaso caso;
    } as;
    TipoStmt tipo; // etiqueta de tipo
} Stmt;
