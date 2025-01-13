#pragma once

// Funções de impressão para tipos específicos de diagnósticos

#include "diagnostics/core.h"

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

#define X(name) void diag_##name##_suggest(const Diagnostic *diag);
LIST_OF_DIAGNOSTICS_WITH_SUGGEST
#undef X
