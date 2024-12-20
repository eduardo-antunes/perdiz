#pragma once

// Funções utilitárias para a inserção de diagnósticos de tipos específicos em
// vetor de diagnósticos. Amplamente usado no compilador

#include "loc.h"
#include "tokens.h"
#include "unicode.h"
#include "diagnostics/core.h"

void diagnostic_push_any_message(DiagnosticVec *vec, Loc loc, Severity sev,
        const char *message);

void diagnostic_push_bad_utf8(DiagnosticVec *vec, Loc loc, utf8_err error_code);

void diagnostic_push_unrecognized(DiagnosticVec *vec, Loc loc, ch32 unrecognized);

void diagnostic_push_invalid_escape(DiagnosticVec *vec, Loc loc, ch32 escape_ch);

void diagnostic_push_unexpected_tok(DiagnosticVec *vec, Token obtained,
                const TipoToken *expected, size_t num_expected);

void diagnostic_push_unexpected_tok_msg(DiagnosticVec *vec, Token obtained,
                const char *expected_msg);
