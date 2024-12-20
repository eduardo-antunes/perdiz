#pragma once

// Definições de diagnósticos identificados durante o parsing, isto é,
// sintáticos e semânticos. Tais diagnósticos estão entre os mais elaborados em
// termos de estrutura, o que justifica sua definição de forma separada

#include "tokens.h"

// Token inesperado + lista de tokens possíveis
typedef struct {
    const TipoToken *expected;
    size_t num_expected;
    TipoToken obtained;
} UnexpectedTok;

// Token inesperado + mensagem sobre possibilidades
typedef struct {
    const char *expected_msg;
    TipoToken obtained;
} UnexpectedTokMsg;
