#pragma once

// Define a geração de código C, o backend mais simples entre os planejados

#include <stdio.h>
#include "string/view.h"
#include "def/prog_desc.h"

// Prefixo acrescentado aos identificadores de uso interno na saída
#define CODE_prefix "__rasc_"

// Contexto da geração
typedef struct {
    FILE *out;
    ProgramDesc prog;
    int loop_depth;
} CodeContext;

void code_ctx_init(CodeContext *ctx, ProgramDesc prog, FILE *out);

// Gera o código para o programa completo
void code_gen(CodeContext *ctx);

// Emite o código dado no arquivo de saída
void code_emit(CodeContext *ctx, const char *fmt, ...);

// -----------------------------------------------------------------------------

// Emite um tipo por si só; menos útil do que parece
// Funciona apenas para tipos não vetoriais
void code_tipo_s(CodeContext *ctx, Tipo tipo);

// Emitem uma associação entre o nome dado e o tipo fornecido ("type lowering").
// Precisam receber o nome além do tipo porque, muitas vezes, o nome fica
// infixado no tipo (uma peculiaridade curiosa do estilo C)
void code_tipo(CodeContext *ctx, Tipo tipo, StringView name);
void code_tipo_ptr(CodeContext *ctx, Tipo tipo, StringView name);

// Emite declaração de tipo estrutura
void code_tipo_estrut_decl(CodeContext *ctx, Tipo tipo);

// -----------------------------------------------------------------------------

// Funções para emissão de cada tipo de elemento no programa de entrada
void code_call(CodeContext *ctx, FunCall call);
void code_expr(CodeContext *ctx, Expr *expr);
void code_lval(CodeContext *ctx, Lval *lval);
void code_stmt(CodeContext *ctx, Stmt *stmt);
