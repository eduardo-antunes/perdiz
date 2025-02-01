#pragma once

#include "ast/stmt.h"

// Imprime a AST de forma legível, o que é muito útil para depuração
void ast_pretty_print(const Stmt *prog);
