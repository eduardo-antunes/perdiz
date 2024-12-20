#pragma once

// Definições relacionadas a diagnósticos sintáticos

#include <stddef.h>
#include "tokens.h"

typedef struct ctx DiagContext;
typedef struct diag Diagnostic;

// Um erro de token inesperado deve não só dizer qual foi o token inesperado,
// mas também listar as possibilidades esperadas. Em C, para facilitar, isso
// significa um ponteiro para um vector de possibilidades mais o seu tamanho.
typedef struct {
    const TipoToken *expected;
    size_t num_expected;
    TipoToken obtained;
} UnexpectedTok;

void print_unexpected_tok(const DiagContext *ctx, const Diagnostic *diag);

void suggest_unexpected_tok(const DiagContext *ctx, const Diagnostic *diag);

typedef struct {
    const char *expected_msg;
    TipoToken obtained;
} UnexpectedTokMsg;

void print_unexpected_tok_msg(const DiagContext *ctx, const Diagnostic *diag);

void suggest_unexpected_tok_msg(const DiagContext *ctx, const Diagnostic *diag);
