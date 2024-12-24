#pragma once

#include "ast/stmt/core.h"

#define X(name) void stmt_##name##_print(const Stmt *stmt, int level);
LIST_OF_STATEMENTS
#undef X
