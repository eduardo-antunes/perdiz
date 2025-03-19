#pragma once

// Funções utilitárias relacionadas à inserção de tipos específicos de
// diagnósticos em um vetor de diagnósticos. São o principal método de
// inicialização de diagnósticos

#include <stddef.h>

#include "utils.h"
#include "tokens.h"

#include "strings/view.h"
#include "diagnostics/core.h"

typedef struct diag_vec DiagnosticVec;

void diag_message(DiagnosticVec *vec, Loc loc, Severity sev,
    const char *message);

void diag_message_s(DiagnosticVec *vec, Loc loc, Severity sev,
    const char *message, const char *suggestion);

void diag_utf8_error(DiagnosticVec *vec, Loc loc, utf8_err error_code);

void diag_unrecognized(DiagnosticVec *vec, Loc loc, ch32 unrecognized);

void diag_invalid_escape(DiagnosticVec *vec, Loc loc, ch32 escape_ch);

// -----------------------------------------------------------------------------

void diag_unexpected_tok(DiagnosticVec *vec, Token obtained,
    TipoToken expected);

void diag_unexpected_tok_var(DiagnosticVec *vec, Token obtained,
    const TipoToken *expected, size_t num_expected);

void diag_unexpected_tok_msg(DiagnosticVec *vec, Token obtained,
    const char *expected_msg);

// -----------------------------------------------------------------------------

void diag_unexpected_type(DiagnosticVec *vec, ExprData obtained, Tipo expected);

void diag_unexpected_type_msg(DiagnosticVec *vec, ExprData obtained,
    const char *message);

void diag_unexpected_type_sim(DiagnosticVec *vec, ExprData obtained,
    TipoSimples expected);

void diag_unexpected_type_num(DiagnosticVec *vec, ExprData obtained);

// -----------------------------------------------------------------------------

void diag_undefined_ref(DiagnosticVec *vec, Loc loc, StringView name,
        bool is_const);

void diag_redeclaration(DiagnosticVec *vec, Loc loc, StringView name,
        bool is_const);

void diag_incorrect_arg_count(DiagnosticVec *vec, Loc loc, StringView name,
        size_t expected, size_t obtained);
