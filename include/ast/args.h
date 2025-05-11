#pragma once

#include <stdbool.h>

// Pré-declarações (adoro C)
typedef struct expr Expr;
typedef struct lval Lval;

typedef struct {
    bool ref;
    union { Expr *val; Lval *ref; } as;
} Arg;

#define VEC_decl
#define VEC_name   Args
#define VEC_type   Arg
#define VEC_(name) args_vec_##name
#include "data/vec.h"

#define ARENA_decl
#define ARENA_name   ArgsArena
#define ARENA_type   Args
#define ARENA_(name) args_arena_##name
#define ARENA_elem_init(e) args_vec_init(e)
#define ARENA_elem_free(e) args_vec_free(e)
#include "data/arena.h"

// Adiciona um argumento passado por valor
void args_push_val(Args *args, Expr *expr);

// Adiciona um argumento passado por referência
void args_push_ref(Args *args, Lval *lval);

// Inicializa argumento posicional passado por valor
void args_set_val(Args *args, int n, Expr *expr);

// Inicializa argumento posicional passado por referência
void args_set_ref(Args *args, int n, Lval *lval);
