#pragma once

// Define a forma de representação utilizada para instruções na AST

#include "symbols/core.h"
#include "ast/expr/core.h"

#define LIST_OF_STATEMENTS \
    X(seja)

typedef enum {
# define X(name) STMT_##name,
    LIST_OF_STATEMENTS
# undef X
   NUM_STATEMENTS,
} TipoStmt;

typedef struct stmt {
    union {
        struct {
            SymbolId sym;
            const Expr *init_expr;
        } seja;
    } as;
    TipoStmt tipo; // etiqueta de tipo
} Stmt;
