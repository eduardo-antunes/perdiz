#pragma once

// Alocador de memória para nós de instrução na AST

#include <stddef.h>
typedef struct stmt_reg StmtRegion;
typedef struct stmt Stmt;

typedef struct stmt_arena {
    StmtRegion *first, *last;
    size_t total_capacity;
} StmtArena;

void stmt_arena_init(StmtArena *a);

void stmt_arena_free(StmtArena *a);

Stmt *stmt_arena_new(StmtArena *a);
