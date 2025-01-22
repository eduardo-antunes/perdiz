#pragma once

#include "operators.h"
#include "ast/expr/core.h"
#include "ast/expr/arena.h"

// Constant folding (dobra de constantes) é uma otimização simples em que
// expressões compostas por literais são calculadas em tempo de compilação.
// Aqui, esse cálculo acontece em tempo de emissão da AST por meio do uso
// das funções abaixo nos utilitários de inicialização de expressões.

// As funções abaixo retornam nulo quando a dobra não é possível. Quando é
// possível, desalocam os nós dados, assumindo que eles foram os últimos a
// serem alocados na arena.

Expr *expr_fold_una(ExprArena *a, UnOp op, Expr *rhs);
Expr *expr_fold_bin(ExprArena *a, Expr *lhs, BinOp op, Expr *rhs);
