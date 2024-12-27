#pragma once

// Alocador de memória para nós de instrução na AST

#include <stddef.h>
#include "utils/arena.h"

typedef struct stmt_reg StmtRegion;
typedef struct stmt Stmt;

typedef struct stmt_arena {
    VecArena *vecs; // injeção externa
    StmtRegion *first, *last;
    size_t total_capacity;
} StmtArena;

void stmt_arena_init(StmtArena *a, VecArena *vecs);

void stmt_arena_free(StmtArena *a);

// Aloca um novo nó de instrução
Stmt *stmt_arena_new(StmtArena *a);

// Aloca um vetor de ponteiros, a ser usado para referenciar n instruções a
// partir de um nó específico (i.e. em blocos de instrução)
GenericVec *stmt_arena_new_vec(StmtArena *a);
