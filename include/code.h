#pragma once

// Define a geração de código C, o backend mais simples entre os planejados

#include <stdio.h>
#include "string/core.h"
#include "def/prog_desc.h"

// Prefixo acrescentado aos identificadores de uso interno
#define CODE_prefix "__rasc_"

// Contexto da geração
typedef struct {
    FILE *out;
    ProgramDesc prog;
    String buf; // buffer para escritas temporárias
} CodeContext;

void code_ctx_init(CodeContext *ctx, ProgramDesc prog, FILE *out);
void code_ctx_free(CodeContext *ctx);

// Gera o código para o programa completo
void code_gen(CodeContext *ctx);

// Emite o código dado no arquivo de saída
void code_emit(CodeContext *ctx, const char *fmt, ...);

// Retorna o buffer de escritas como uma string C
const char *codebuf_get(CodeContext *ctx);

// Emite o ambiente de tipagem do programa, i.e. os tipos que devem estar
// definidos para que ele funcione corretamente
void code_type_env(CodeContext *ctx);

// -----------------------------------------------------------------------------

// Funções para emissão de cada tipo de elemento no programa de entrada
void code_call(CodeContext *ctx, FunCall call);
void code_tipo(CodeContext *ctx, Tipo tipo);
void code_expr(CodeContext *ctx, Expr *expr);
void code_lval(CodeContext *ctx, Lval *lval);
void code_stmt(CodeContext *ctx, Stmt *stmt);
