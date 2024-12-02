#pragma once

#include "expr.h"

// Impressão legível da árvore sintática abstrata. Esse é um recurso valioso de
// depuração da análise sintática. Utiliza um formato simplificado para não
// complicar demais a lógica de impressão

void expr_pretty_print(const Expr *expr); // função principal

// Igual à função normal de impressão, mas utiliza um nível de indentação
// específico como base. Usado para aninhamento
void expr_pretty_print_with(const Expr *expr, int indent_level);
