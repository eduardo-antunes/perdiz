#pragma once

// Funções de impressão para tipos específicos de diagnósticos

#include "diagnostics/core.h"

// Impressão de mensagens de diagnóstico propriamente ditas
#define X(name) void print_##name(const Diagnostic *diag);
LIST_OF_DIAGNOSTICS
#undef X

// Impressão de "sugestões", mensagens secundárias que aparecem no final de
// diagnósticos. Nem todo tipo específico define tais funções

void suggest_unexpected_tok(const Diagnostic *diag);

void suggest_unexpected_tok_msg(const Diagnostic *diag);
