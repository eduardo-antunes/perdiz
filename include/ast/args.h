#pragma once

#include <stddef.h>
#include <stdbool.h>

// Pré-declarações (adoro C)
typedef struct expr Expr;
typedef struct lval Lval;

typedef struct {
    bool ref;
    union {
        Expr *val;
        Lval *ref;
    } as;
} Arg;

typedef struct {
    Arg *contents;
    size_t count, capacity;
} Args;

void args_init(Args *args);
void args_free(Args *args);

// Adiciona um argumento passado por valor
void args_push_val(Args *args, Expr *expr);

// Adiciona um argumento passado por referência
void args_push_ref(Args *args, Lval *lval);

// Aumenta o vetor para o tamanho necessário
void args_resize(Args *args, size_t capacity);

// Inicializa argumento posicional passado por valor
void args_set_val(Args *args, size_t n, Expr *expr);

// Inicializa argumento posicional passado por referência
void args_set_ref(Args *args, size_t n, Lval *lval);

typedef struct {
    struct args_region *first, *last;
    size_t total_capacity;
} ArgsArena;

void args_arena_init(ArgsArena *ar);
void args_arena_free(ArgsArena *ar);
Args *args_arena_new(ArgsArena *ar);
