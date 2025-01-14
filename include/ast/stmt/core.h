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
    X(chega)               \
    X(proximo)

typedef enum {
# define X(name) STMT_##name,
    LIST_OF_STATEMENTS
# undef X
   NUM_STATEMENTS,
} TipoStmt;

typedef struct {
    Expr *expr;
    SymbolId sym;
} StmtSeja;

typedef struct {
    Lval *lval;
    Expr *expr;
} StmtAtrib;

typedef struct {
    Expr *condition;
    struct stmt *then_do, *else_do;
} StmtSe;

typedef struct {
    Expr *condition;
    struct stmt *then_do;
} StmtCaso; // caso individual

typedef struct {
    Lval *controle;
    GenericVec *casos;
} StmtEscolha;

typedef struct {
    Expr *condition;
    struct stmt *body;
} StmtEnquanto;

typedef struct stmt {
    union {
        GenericVec *block; // ponteiros para Stmt
        StmtSeja seja;
        StmtAtrib atrib;
        StmtSe se;
        StmtEscolha escolha;
        StmtCaso caso;
        StmtEnquanto enquanto;
    } as;
    TipoStmt tipo; // etiqueta de tipo
} Stmt;
