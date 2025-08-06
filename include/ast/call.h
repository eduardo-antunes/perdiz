#pragma once

// Define a forma de representação utilizada para chamadas de função na AST
// Funções podem aparecer tanto em um contexto de expressão quanto de instrução

#include "sym.h"
#include <stdbool.h>

typedef struct expr Expr;
typedef struct lval Lval;

// Um argumento pode ser representado como uma expressão ou como um lvalue,
// a depender da maneira como é passado (por valor ou por referência)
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
#include "data/arena.h"

// Representação de uma chamada
typedef struct {
    Symbol sym;
    Args *args;
} Call;

// -----------------------------------------------------------------------------

// Aloca espaço para mais um argumento
void args_increase(Args *args);

// Adiciona um argumento passado por valor
void args_push_val(Args *args, Expr *expr);

// Adiciona um argumento passado por referência
void args_push_ref(Args *args, Lval *lval);

// Inicializa argumento posicional passado por valor
void args_set_val(Args *args, int n, Expr *expr);

// Inicializa argumento posicional passado por referência
void args_set_ref(Args *args, int n, Lval *lval);
