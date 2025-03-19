#pragma once

// Definições da estrutura de tipos específicos de diagnósticos

#include <stddef.h>
#include <stdbool.h>

#include "tokens.h"
#include "tipos/core.h"
#include "strings/view.h"

typedef struct {
    const char *message, *suggestion;
} Message_s;

typedef struct {
    StringView name; // internalizado
    bool is_const;
} SymbolErr;

typedef struct {
    StringView name; // internalizado
    size_t expected, obtained;
} IncorrectArgCount;

// Tokens inesperados ----------------------------------------------------------

typedef struct {
    TipoToken expected, obtained;
} UnexpectedTok;

typedef struct {
    const TipoToken *expected; // estático
    size_t num_expected;
    TipoToken obtained;
} UnexpectedTokVar;

// Possibilidades amplas quanto ao que era esperado
typedef struct {
    const char *expected_msg;
    TipoToken obtained;
} UnexpectedTokMsg;

// Tipos inesperados -----------------------------------------------------------

typedef struct {
    Tipo expected, obtained;
} UnexpectedType;

typedef struct {
    const char *message;
    Tipo obtained;
} UnexpectedTypeMsg;

typedef struct {
    Tipo obtained;
    TipoSimples expected;
} UnexpectedTypeSim;
