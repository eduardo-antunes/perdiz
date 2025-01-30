#pragma once

// Define funções utilitárias para a alocação de tipos específicos de expressões
// em uma arena específica, o que ajuda a isolar melhor a sua representação
// interna das partes do parser que as emitem, além de ser conveniente.

#include <stdint.h>

#include "valor.h"
#include "unicode.h"
#include "operators.h"
#include "utils/vec.h"

#include "strings/view.h"
#include "ast/lval/core.h"

#include "ast/expr/core.h"
#include "ast/expr/arena.h"

Expr *expr_inteiro_new(ExprArena *arena, int64_t inteiro);

Expr *expr_real_new(ExprArena *arena, double real);

Expr *expr_logico_new(ExprArena *arena, bool logico);

Expr *expr_valor_new(ExprArena *arena, Valor val);

Expr *expr_carac_new(ExprArena *arena, ch32 ch);

Expr *expr_texto_new(ExprArena *arena, StringView text);

Expr *expr_ref_new(ExprArena *arena, Lval *ref);

Expr *expr_vetor_new(ExprArena *arena, GenericVec *elems);

Expr *expr_unaria_new(ExprArena *arena, UnOp op, Expr *rhs);

Expr *expr_binaria_new(ExprArena *arena, Expr *lhs, BinOp op, Expr *rhs);
