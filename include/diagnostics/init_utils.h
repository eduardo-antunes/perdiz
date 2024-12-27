#pragma once

// Funções utilitárias relacionadas à inserção de tipos específicos de
// diagnósticos em um vetor de diagnósticos. São o principal método de
// inicialização de diagnósticos

#include "tokens.h"
#include "strings/core.h"
#include "diagnostics/core.h"

typedef struct diag_vec DiagnosticVec;

void diag_message(DiagnosticVec *vec, Loc loc, Severity sev,
    const char *message);

void diag_utf8_error(DiagnosticVec *vec, Loc loc, utf8_err error_code);

void diag_unrecognized(DiagnosticVec *vec, Loc loc, ch32 unrecognized);

void diag_invalid_escape(DiagnosticVec *vec, Loc loc, ch32 escape_ch);

// -----------------------------------------------------------------------------

void diag_unexpected_tok(DiagnosticVec *vec, Token obtained,
    const TipoToken *expected, size_t num_expected);

void diag_unexpected_tok2(DiagnosticVec *vec, Token obtained,
    TipoToken expected);

void diag_unexpected_tok_msg(DiagnosticVec *vec, Token obtained,
    const char *expected_msg);

void diag_unexpected_type(DiagnosticVec *vec, Loc loc, Tipo obtained,
    const TipoSimples *expected, size_t num_expected);

void diag_unexpected_type2(DiagnosticVec *vec, Loc loc, Tipo obtained,
    Tipo expected);

// -----------------------------------------------------------------------------

void diag_undefined_ref(DiagnosticVec *vec, Loc loc, const StringView *name,
        bool is_const);

void diag_redeclaration(DiagnosticVec *vec, Loc loc, const StringView *name,
        bool is_const);

void diag_const_atrib(DiagnosticVec *vec, Loc loc, const StringView *name);
