#pragma once

#include "def/prog_desc.h"
#include <stdio.h>

// Gera código C correspondente ao módulo fornecido
void codegen_c(ProgramDesc in, FILE *out);

// -----------------------------------------------------------------------------

typedef struct {
    ProgramDesc in;
    FILE *out;
} CodegenState;

// Emite código para o arquivo de saída, mesmo uso do printf
void codegen_emit(CodegenState *c, const char *format, ...);

// Geram código C correspondente a uma expressão, lval ou instrução
void codegen_c_expr(CodegenState *c, Expr *expr);
void codegen_c_lval(CodegenState *c, Lval *lval);
void codegen_c_stmt(CodegenState *c, Stmt *stmt);

// Geram código C correspondente a um tipo ou chamada de função
void codegen_c_call(CodegenState *c, FunCall call);
void codegen_c_tipo(CodegenState *c, Tipo tipo);
