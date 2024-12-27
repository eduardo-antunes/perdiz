#pragma once

// Definições das representações concretas dos diversos tipos de instruções

#include <stddef.h>
#include "symbols/core.h"

typedef struct stmt Stmt;
typedef struct expr Expr;

typedef struct {
    Stmt **statements;
    size_t num_stmts;
} StmtBlock;

typedef struct {
    SymbolId sym;
    const Expr *init_expr;
} StmtSeja;

// Sim, igual à instrução seja. Não faz mal
typedef struct {
    SymbolId sym;
    const Expr *expr;
} StmtAtrib;
