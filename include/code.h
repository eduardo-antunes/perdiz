/*
Esse arquivo é parte do compilador da linguagem perdiz.
Copyright (C) 2025  Eduardo Antunes S. Vieira <eduardoantunes986@gmail.com>

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#pragma once

// Define a geração de código C, o backend mais simples entre os planejados

#include <stdio.h>
#include "string/view.h"
#include "def/prog_desc.h"

// Indentar o código não é estritamente necessário e não é feito à risca, mas um
// pouco de indentação torna o código gerado mais legível
#define CODE_indent "    "

// Prefixo para identificadores de uso reservado
#define CODE_pre "__perdiz_"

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

// Emite um cast para o tipo dado
void code_tipo_cast(CodeContext *ctx, Tipo tipo);

// Emite um par de nome e tipo. A necessidade dessa função se dá pelo fato de
// que, na declaração de vetores, por exemplo, o identificador deve ficar
// infixado no tipo, dificultando sua separação
void code_tipo(CodeContext *ctx, Tipo tipo, StringView name);

// Igual a code_tipo, mas emite o tipo como ponteiro
void code_tipo_ptr(CodeContext *ctx, Tipo tipo, StringView name);

// -----------------------------------------------------------------------------

// Funções para emissão de cada tipo de elemento no programa de entrada
void code_call(CodeContext *ctx, Call call, const Params *p);
void code_expr(CodeContext *ctx, Expr *expr);
void code_lval(CodeContext *ctx, Lval *lval);
void code_stmt(CodeContext *ctx, Stmt *stmt);
