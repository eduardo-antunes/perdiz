#pragma once

// Define a forma de representação geral utilizada para instruções na AST

#include "utils/vec.h"
#include "symbols/core.h"
#include "ast/expr/core.h"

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
        GenericVec *block;

        struct {
            Expr *init_expr;
            SymbolId sym;
        } seja;

        struct {
            Expr *expr;
            SymbolId sym;
        } atrib;
    } as;
    TipoStmt tipo; // etiqueta de tipo
} Stmt;
