#pragma once

// Define a forma de representação geral utilizada para instruções na AST

#include "symbols/core.h"
#include "ast/stmt/kinds.h"

#define LIST_OF_STATEMENTS \
    X(block)               \
    X(seja)                \
    X(atrib)

typedef enum {
# define X(name) STMT_##name,
    LIST_OF_STATEMENTS
# undef X
   NUM_STATEMENTS,
} TipoStmt;

typedef struct stmt {
    union {
        StmtBlock block;
        StmtSeja seja;
        StmtAtrib atrib;
    } as;
    TipoStmt tipo; // etiqueta de tipo
} Stmt;
