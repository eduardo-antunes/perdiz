#pragma once

// Definições de diagnósticos identificados durante o parsing, isto é,
// sintáticos e semânticos. Tais diagnósticos estão entre os mais elaborados em
// termos de estrutura, o que justifica sua definição de forma separada

#include <stddef.h>
#include <stdbool.h>

#include "tokens.h"
#include "tipos/core.h"
#include "strings/core.h"

// Token inesperado + lista de tokens possíveis
typedef struct {
    const TipoToken *expected;
    size_t num_expected;
    TipoToken obtained;
} UnexpectedTok;

// Token inesperado + token possível
typedef struct {
    TipoToken expected, obtained;
} UnexpectedTok2;

// Token inesperado + mensagem sobre possibilidades
typedef struct {
    const char *expected_msg;
    TipoToken obtained;
} UnexpectedTokMsg;

// Referência indefinida
typedef struct {
    const StringView *name; // internalizado
    bool is_const;
} UndefinedRef;

// Tipo inesperado + lista de tipos simples possíveis
typedef struct {
    const TipoSimples *expected;
    size_t num_expected;
    Tipo obtained;
} UnexpectedType;

// Tipo inesperado + tipo específico esperado
typedef struct {
    Tipo expected, obtained;
} UnexpectedType2;
