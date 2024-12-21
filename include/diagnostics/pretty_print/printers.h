#pragma once

// Funções de impressão para tipos específicos de diagnósticos

#include "diagnostics/core.h"

// Impressão de mensagens de diagnóstico propriamente ditas
#define X(name) void diag_##name##_print(const Diagnostic *diag);
LIST_OF_DIAGNOSTICS
#undef X

// Impressão de "sugestões", mensagens secundárias que aparecem no final de
// diagnósticos. Nem todo tipo específico define tais funções

void diag_unexpected_tok_suggest(const Diagnostic *diag);

void diag_unexpected_tok_msg_suggest(const Diagnostic *diag);
