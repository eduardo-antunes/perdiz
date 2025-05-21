#pragma once

// Define a geração de código C, o backend mais simples entre os planejados

#include <stdio.h>

#include "string/core.h"
#include "string/repo.h"
#include "def/prog_desc.h"
#include "string/view.h"

#define CODE_prefix "__rasc_"

// Contexto da geração
typedef struct {
    FILE *out;
    ProgramDesc prog; // representação do programa de entrada
    StringRepo names; // nomes de tipo já declarados no código gerado
    String pad;       // buffer temporário para escrita de strings
} CodeContext;

void code_ctx_init(CodeContext *ctx, ProgramDesc prog, FILE *out);
void code_ctx_free(CodeContext *ctx);

// Gera o código para o programa completo
void code_gen(CodeContext *ctx);

// Emite o código dado no arquivo de saída
void code_emit(CodeContext *ctx, const char *fmt, ...);

// Emite o conteúdo do buffer temporário no arquivo de saída, apagando-o
void code_scratch_emit(CodeContext *ctx);

// Apaga os conteúdos do buffer temporário
void code_scratch_clear(CodeContext *ctx);

// Retorna os conteúdos do buffer temporário
StringView code_scratch_get(const CodeContext *ctx);

// Emite o ambiente de tipagem do programa, i.e. os tipos que devem existir
// para que ele funcione adequadamente. É chamado como parte da emissão do
// prólogo do programa
void code_type_env(CodeContext *ctx);

// -----------------------------------------------------------------------------

void code_call(CodeContext *ctx, FunCall call);
void code_tipo(CodeContext *ctx, Tipo tipo);
void code_expr(CodeContext *ctx, Expr *expr);
void code_lval(CodeContext *ctx, Lval *lval);
void code_stmt(CodeContext *ctx, Stmt *stmt);
