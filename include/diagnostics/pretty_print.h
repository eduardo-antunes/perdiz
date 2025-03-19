#pragma once

// A forma padrão de relatar diagnósticos ao programador é imprimí-los de
// maneira clara e agradável; esse módulo define isso de maneira geral

#include "diagnostics/vec.h"
#include "diagnostics/core.h"

#define eprintf(...) fprintf(stderr, __VA_ARGS__)

// Para que diagnósticos de tipos diferentes sejam impressos de forma distinta,
// são definidos impressores específicos para cada um. Tais impressores devem
// seguir essa assinatura
typedef void (*DiagPrinter)(const Diagnostic *);

// Impressão de mensagens de diagnóstico propriamente ditas
#define X(name) void diag_##name##_print(const Diagnostic *diag);
LIST_OF_DIAGNOSTICS
#undef X

// Impressão de "sugestões", mensagens secundárias que aparecem no final de
// diagnósticos. Nem todo tipo específico define tais funções

#define LIST_OF_DIAGNOSTICS_WITH_SUGGEST \
    X(message_s)                         \
    X(unexpected_tok)                    \
    X(unexpected_tok_var)                \
    X(unexpected_tok_msg)                \
                                         \
    X(unexpected_type)                   \
    X(unexpected_type_msg)               \
    X(unexpected_type_sim)               \
    X(unexpected_type_num)               \
                                         \
    X(incorrect_arg_count)

#define X(name) void diag_##name##_suggest(const Diagnostic *diag);
LIST_OF_DIAGNOSTICS_WITH_SUGGEST
#undef X

void diagnostics_pretty_print(const DiagnosticVec *diags, const char *filename,
    const char *source_code);
