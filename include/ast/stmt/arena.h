#pragma once

// Alocador de memória para nós de instrução na AST

#include <stddef.h>

typedef struct stmt_reg StmtRegion;
typedef struct stmt Stmt;

typedef struct stmt_arena {
    Stmt **stmt_pointers; // ponteiros para instruções que apontam para N outras (blocos)
    StmtRegion *first, *last;
    size_t total_capacity;
    // Capacidade e contagem dos stmt_pointers
    size_t ptr_count, ptr_capacity;
} StmtArena;

void stmt_arena_init(StmtArena *a);

void stmt_arena_free(StmtArena *a);

// Aloca um novo nó de instrução
Stmt *stmt_arena_get_new(StmtArena *a);

// Aloca um ponteiro para uma instrução no vetor de ponteiros
Stmt **stmt_arena_get_new_ptr(StmtArena *a);
