#pragma once

#include "ast/expr.h"
#include "utils/strings.h"

// Define funções utilitárias para a alocação e desalocação de expressões de
// tipos concretos específicos. Isso ajuda a melhor isolar a representação
// interna das expressões do código que as utiliza, além de ser conveniente

typedef void (*ExprDestructor)(Expr *); // assinatura dos desalocadores

// Literais --------------------------------------------------------------------

Expr *expr_inteiro_new(int64_t inteiro);

Expr *expr_real_new(double real);

Expr *expr_logico_new(bool logico);

Expr *expr_texto_new(const StringView *text);

// Expressões unárias ----------------------------------------------------------

Expr *expr_unaria_new(UnOp op, Expr *rhs);

void expr_unaria_free(Expr *expr);

// Expressões binárias ---------------------------------------------------------

Expr *expr_binaria_new(Expr *lhs, BinOp op, Expr *rhs);

void expr_binaria_free(Expr *expr);
