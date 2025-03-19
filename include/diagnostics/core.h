#pragma once

// Definições gerais de diagnósticos. Um diagnóstico é definido por seu tipo,
// localização e severidade; cada tipo específico possui dados adicionais que
// permitem dar uma descrição detalhada do erro

#include "utils.h"
#include "unicode.h"
#include "diagnostics/kinds.h"
#include <stddef.h>

typedef enum {
    SEV_error = 0,
    SEV_warning,
    SEV_hint,
} Severity;

// Lista de tipos específicos de diagnósticos. Essa é um uso particularmente
// interessante do preprocessador: uma X-macro, que permite evitar repetição
#define LIST_OF_DIAGNOSTICS \
    X(message)              \
    X(message_s)            \
    X(utf8_error)           \
    X(unrecognized)         \
    X(invalid_escape)       \
                            \
    X(unexpected_tok)       \
    X(unexpected_tok_var)   \
    X(unexpected_tok_msg)   \
                            \
    X(unexpected_type)      \
    X(unexpected_type_msg)  \
    X(unexpected_type_sim)  \
    X(unexpected_type_num)  \
                            \
    X(undefined_ref)        \
    X(redeclaration)        \
    X(incorrect_arg_count)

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
        Message_s message_s;
        utf8_err utf8_error;
        ch32 unrecognized;  // usado para unrecognized e invalid_escape
        SymbolErr sym_err;  // erros relacionados a símbolos

        UnexpectedTok    unexpected_tok;
        UnexpectedTokVar unexpected_tok_var;
        UnexpectedTokMsg unexpected_tok_msg;

        UnexpectedType    unexpected_type;
        UnexpectedTypeMsg unexpected_type_msg;
        UnexpectedTypeSim unexpected_type_sim;
        Tipo              unexpected_type_num; // esperava numérico

        IncorrectArgCount incorrect_arg_count;
    } as;
} Diagnostic;
