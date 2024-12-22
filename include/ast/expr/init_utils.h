#pragma once

// Define funções utilitárias para a alocação de tipos específicos de expressões
// em uma arena específica, o que ajuda a isolar melhor a sua representação
// interna das partes do parser que as emitem, além de ser conveniente.

// Note que o uso de uma arena elimina a necessidade de funções específicas de
// desalocação, pois a desalocação da própria arena libera toda a memória
// utilizada para expressões de forma automática e eficiente

#include <stdint.h>

#include "strings/core.h"
#include "symbols/core.h"
#include "ast/expr/extra.h"

typedef struct expr Expr;
typedef struct expr_arena ExprArena;

Expr *expr_inteiro_new(ExprArena *expr_arena, int64_t inteiro);

Expr *expr_real_new(ExprArena *expr_arena, double real);

Expr *expr_logico_new(ExprArena *expr_arena, bool logico);

Expr *expr_texto_new(ExprArena *expr_arena, const StringView *text);

Expr *expr_sym_new(ExprArena *expr_arena, SymbolId sym);

Expr *expr_vetor_new(ExprArena *expr_arena, Expr **items, size_t num_items);

Expr *expr_unaria_new(ExprArena *expr_arena, UnOp op, Expr *rhs);

Expr *expr_binaria_new(ExprArena *expr_arena, Expr *lhs, BinOp op, Expr *rhs);
