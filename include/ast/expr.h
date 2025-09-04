/*
Esse arquivo é parte do compilador da linguagem perdiz.
Copyright (C) 2025  Eduardo Antunes S. Vieira <eduardoantunes986@gmail.com>

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#pragma once

// Define a forma de representação utilizada para expressões na AST

#include <stdint.h>
#include <stdbool.h>

#include "tipos.h"
#include "ast/call.h"
#include "ast/lval.h"

#include "utils/unicode.h"
#include "utils/ptr_vec.h"

#include "def/operators.h"
#include "string/view.h"

#define LIST_exprs \
    X(inteiro)     \
    X(real)        \
    X(logico)      \
    X(carac)       \
    X(texto)       \
    X(lval)        \
    X(unaria)      \
    X(binaria)     \
    X(tipo_conv)   \
    X(func)        \
    X(vetor)       \
    X(estrut)

typedef enum {
# define X(name) EXPR_##name,
    LIST_exprs
    NUM_EXPR
# undef X
} TipoExpr;

typedef struct expr Expr;
struct expr {
    union {
        int32_t inteiro;
        double real;
        bool logico;
        ch32 carac;
        StringView texto;
        Lval *lval;

        struct { Expr *rhs; UnOp op; } unaria;
        struct { Expr *lhs, *rhs; BinOp op; } binaria;
        struct { Expr *lhs; Tipo tipo; } tipo_conv;
        Call func;

        // Esses dois últimos não são, estritamente falando, expressões
        // propriamente ditas, pois só podem aparecer em inicializações. No
        // entanto, reconhecê-los como expressões facilita algumas coisas
        PtrVec *vetor;
        PtrVec *estrut;
    } as;
    TipoExpr tipo;
    // Se o tipo da expressão é simples, armazenamos o tipo aqui. Isso é
    // necessário para implementar chamadas de funções variádicas no backend;
    // é uma pequena gambiarra, mas funciona
    TipoSimples dt;
};

#define ARENA_decl
#define ARENA_name   ExprArena
#define ARENA_type   Expr
#define ARENA_(name) expr_arena_##name
#include "data/arena.h"

// -----------------------------------------------------------------------------

typedef struct ast Ast;

Expr *expr_inteiro_new(Ast *ast, int32_t inteiro);

Expr *expr_real_new(Ast *ast, double real);

Expr *expr_logico_new(Ast *ast, bool logico);

Expr *expr_carac_new(Ast *ast, ch32 ch);

Expr *expr_texto_new(Ast *ast, StringView text);

Expr *expr_lval_new(Ast *ast, Lval *lval, Tipo dt);

Expr *expr_unaria_new(Ast *ast, UnOp op, Expr *rhs, TipoSimples dt);

Expr *expr_binaria_new(Ast *ast, Expr *lhs, BinOp op, Expr *rhs, TipoSimples dt);

Expr *expr_tipo_conv_new(Ast *ast, Expr *expr, Tipo tipo);

Expr *expr_func_new(Ast *ast, Call call, Tipo tipo);

Expr *expr_vetor_new(Ast *ast, PtrVec *elems);

Expr *expr_estrut_new(Ast *ast, PtrVec *field_exprs);
