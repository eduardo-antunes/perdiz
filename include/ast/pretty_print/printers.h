#pragma once

// Define impressores para tipos específicos de expressão

#include "ast/expr/core.h"

#define X(name) void expr_##name##_print(const Expr *expr, int level);
LIST_OF_EXPRS
#undef X
