#pragma once

#include "ast/expr/core.h"

// Impressão legível da árvore sintática abstrata. Esse é um recurso valioso de
// depuração da análise sintática. Utiliza um formato simplificado para não
// complicar demais a lógica de impressão

void expr_pretty_print(const Expr *expr);
