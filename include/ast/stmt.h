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

// Define a forma de representação geral utilizada para instruções na AST

#include <stddef.h>

#include "sym.h"
#include "ast/expr.h"
#include "ast/lval.h"
#include "tipos.h"
#include "utils/ptr_vec.h"

#define LIST_stmts \
    X(block)       \
    X(seja)        \
    X(atrib)       \
    X(se_senao)    \
    X(escolha)     \
    X(caso)        \
    X(enquanto)    \
    X(para)        \
    X(para_pascal) \
    X(para_cada)   \
    X(para_cada_r) \
    X(pare)        \
    X(continue)    \
    X(retorne)     \
    X(func_decl)   \
    X(func)        \
    X(estrut)

typedef enum {
# define X(name) STMT_##name,
    LIST_stmts
    NUM_STATEMENTS
# undef X
} TipoStmt;

typedef struct stmt Stmt;

typedef struct { PtrVec *stmts; bool scope; } Block;
typedef struct { Stmt *body; Symbol sym; } FuncDecl;

typedef struct { Expr *expr; Symbol sym; } Seja;
typedef struct { Lval *lval; Expr *expr; } Atrib;

typedef struct { Expr *cond; Stmt *se, *senao; } SeSenao;
typedef struct { Lval *lval; PtrVec *casos; Stmt *padrao; TipoSimples lval_dt; } Escolha;
typedef struct { Expr *cond; Stmt *body; } Caso;

typedef struct { Expr *cond; Stmt *body; } Enquanto;
typedef struct { Expr *init, *cond; Stmt *post, *body; Symbol i; } Para;
typedef struct { Expr *start, *end, *passo; Stmt *body; Symbol i; } ParaPascal;

typedef struct { Lval *lval; Symbol i; bool reverso; } ParaCada_r;
typedef struct { PtrVec *regras /* ParaCada_r */; Stmt *body; } ParaCada;

// -----------------------------------------------------------------------------

struct stmt {
    union {
        Block block;
        Seja seja;
        Atrib atrib;
        SeSenao se_senao;
        Escolha escolha;
        Caso caso;
        Enquanto enquanto;
        Para para;
        ParaPascal para_pascal;
        ParaCada_r para_cada_r;
        ParaCada para_cada;
        Expr *retorne;
        FuncDecl func_decl;
        Symbol estrut;
        Call func;
    } as;
    TipoStmt tipo; // etiqueta de tipo
};

#define ARENA_decl
#define ARENA_name   StmtArena
#define ARENA_type   Stmt
#define ARENA_(name) stmt_arena_##name
#include "data/arena.h"

// -----------------------------------------------------------------------------

typedef struct ast Ast;

Stmt *stmt_block_new(Ast *ast, PtrVec *statements);

Stmt *stmt_block_noscope_new(Ast *ast, PtrVec *statements);

Stmt *stmt_seja_new(Ast *ast, Symbol sym, Expr *expr);

Stmt *stmt_atrib_new(Ast *ast, Lval *lval, Expr *expr);

Stmt *stmt_se_senao_new(Ast *ast, Expr *cond, Stmt *se, Stmt *senao);

Stmt *stmt_caso_new(Ast *ast, Expr *cond, Stmt *body);

Stmt *stmt_escolha_new(Ast *ast, Lval *controle, TipoSimples lval_dt,
        PtrVec *casos, Stmt *padrao);

Stmt *stmt_enquanto_new(Ast *ast, Expr *cond, Stmt *body);

Stmt *stmt_para_new(Ast *ast, Symbol i, Expr *init,
        Expr *cond, Stmt *post, Stmt *body);

Stmt *stmt_para_pascal_new(Ast *ast, Symbol i, Expr *start,
        Expr *end, Expr *passo, Stmt *body);

Stmt *stmt_regra_para_cada_new(Ast *ast, Symbol i, Lval *lval, bool reverso);
Stmt *stmt_para_cada_new(Ast *ast, PtrVec *regras, Stmt *body);

Stmt *stmt_pare_new(Ast *ast);
Stmt *stmt_continue_new(Ast *ast);

Stmt *stmt_retorne_new(Ast *ast, Expr *expr_retorno);

Stmt *stmt_func_decl_new(Ast *ast, Symbol sym, Stmt *body);

Stmt *stmt_func_new(Ast *ast, Call call);

Stmt *stmt_estrut_new(Ast *ast, Symbol sym);
