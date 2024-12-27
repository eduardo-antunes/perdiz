#pragma once

// Definições gerais de diagnósticos. Um diagnóstico é definido por seu tipo,
// localização e severidade; cada tipo específico possui dados adicionais que
// permitem dar uma descrição detalhada do erro

#include "loc.h"
#include "unicode.h"
#include "diagnostics/kinds.h"

typedef enum {
    SEV_error = 0,
    SEV_warning,
    SEV_hint,
} Severity;

// Lista de tipos específicos de diagnósticos. Essa é um uso particularmente
// interessante do preprocessador: uma X-macro, que permite evitar repetição
#define LIST_OF_DIAGNOSTICS \
    X(message)              \
    X(utf8_error)           \
    X(unrecognized)         \
    X(invalid_escape)       \
                            \
    X(unexpected_tok)       \
    X(unexpected_tok2)      \
    X(unexpected_tok_msg)   \
    X(unexpected_type)      \
    X(unexpected_type2)     \
                            \
    X(undefined_ref)        \
    X(redeclaration)        \
    X(const_atrib)

typedef enum {
# define X(name) DIAG_##name,
    LIST_OF_DIAGNOSTICS
# undef X

    NUM_DIAGS,
} TipoDiagnostic;

typedef struct diag {
    Loc loc;
    Severity severity;
    TipoDiagnostic tipo;

    // Dados de diagnósticos específicos. Alguns são muito simples e requerem
    // poucos dados. Outros são mais elaborados e consistem em structs definidas
    // em outros arquivos
    union {
        const char *message;
        utf8_err utf8_error;
        ch32 unrecognized;  // usado para unrecognized e invalid_escape
        SymbolErr sym_err;  // erros relacionados a símbolos

        UnexpectedTok unexpected_tok;
        UnexpectedTok2 unexpected_tok2;
        UnexpectedTokMsg unexpected_tok_msg;
        UnexpectedType unexpected_type;
        UnexpectedType2 unexpected_type2;
    } as;
} Diagnostic;
