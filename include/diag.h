/*
Esse arquivo é parte do compilador da linguagem perdiz.
Copyright (C) 2025  Eduardo Antunes S. Vieira <eduardoantunes986@gmail.com>

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#pragma once

// Definições gerais de diagnósticos. Um diagnóstico é definido por seu tipo,
// localização e severidade. Cada tipo específico possui dados adicionais que
// permitem dar uma descrição detalhada do que ocorreu ao usuário

#include "sym.h"
#include "tipos.h"

#include "def/attr.h"
#include "def/loc.h"
#include "def/tokens.h"

#include "string/view.h"
#include "utils/unicode.h"

typedef enum {
    SEV_error,
    SEV_warning,
    SEV_hint,
} Severity;

#define LIST_diags          \
    X(message)              \
    X(message_s)            \
                            \
    X(utf8_error)           \
    X(unrecognized)         \
    X(invalid_escape)       \
    X(should_not_be_const)  \
                            \
    X(unexpected_tok)       \
    X(unexpected_tok_var)   \
    X(unexpected_tok_msg)   \
                            \
    X(unexpected_type)      \
    X(unexpected_type_msg)  \
    X(invalid_type_conv)    \
                            \
    X(undefined_ref)        \
    X(redeclaration)        \
    X(unknown_type)         \
    X(out_of_bounds)        \
    X(no_such_field)        \
                            \
    X(not_func)             \
    X(incomp_redecl)        \
    X(wrong_arg_count)      \
    X(wrong_return)         \
    X(missing_return)       \
    X(no_such_arg)

typedef enum {
# define X(name) DIAG_##name,
    LIST_diags
    NUM_DIAGS
# undef X
} TipoDiag;

typedef struct {
    Loc loc;
    Severity sev;
    TipoDiag tipo;
    union {
        const char *message;
        struct {
            const char *message, *suggest;
        } message_s;

        utf8_err utf8_error;
        ch32 unrecognized;

        struct {
            TipoToken expected, obtained;
        } unexpected_tok;
        struct {
            const TipoToken *expected; // estático
            int num_expected;
            TipoToken obtained;
        } unexpected_tok_var;
        struct {
            const char *expected_msg;
            TipoToken obtained;
        } unexpected_tok_msg;

        struct {
            Tipo expected, obtained;
        } unexpected_type;
        struct {
            const char *expected_msg;
            Tipo obtained;
        } unexpected_type_msg;
        struct {
            Tipo dst, src;
        } invalid_type_conv;

        struct {
            StringView name;
            CategoriaSym cat;
        } sym_err;
        int out_of_bounds;
        struct {
            StringView tipo_name;
            StringView field_name;
        } no_such_field;

        struct {
            StringView name;
            int expected, obtained;
        } wrong_arg_count;
        struct {
            StringView name;
            Tipo expected, obtained;
        } wrong_return;
        struct {
            StringView func_name;
            StringView param_name;
        } no_such_arg;
    } as;
} Diagnostic;

#define VEC_decl
#define VEC_name   DiagVec
#define VEC_type   Diagnostic
#define VEC_(name) diag_vec_##name
#include "data/vec.h"

// Ordena os diagnósticos do vetor pela sua localização
void diag_vec_sort(const DiagVec *vec);

// Verifica se há algum diagnóstico com severidade de erro
bool diag_vec_has_error(const DiagVec *vec);

// -----------------------------------------------------------------------------

void diag_message(DiagVec *vec, Loc loc, Severity sev, const char *message);

void diag_message_s(DiagVec *vec, Loc loc, Severity sev, const char *message,
        const char *suggest);

void diag_utf8_error(DiagVec *vec, Loc loc, utf8_err error_code);

void diag_unrecognized(DiagVec *vec, Loc loc, ch32 unrecognized);

void diag_invalid_escape(DiagVec *vec, Loc loc, ch32 escape_ch);

void diag_should_not_be_const(DiagVec *vec, Loc loc, const char *message);

// -----------------------------------------------------------------------------

void diag_unexpected_tok(DiagVec *vec, Token obtained, TipoToken expected);

void diag_unexpected_tok_var(DiagVec *vec, Token obtained,
    const TipoToken *expected, int num_expected);

void diag_unexpected_tok_msg(DiagVec *vec, Token obtained,
    const char *expected_msg);

// -----------------------------------------------------------------------------

void diag_unexpected_type(DiagVec *vec, ExprData obtained, Tipo expected);

void diag_unexpected_type_msg(DiagVec *vec, ExprData obtained,
    const char *expected_msg);

#define diag_unexpected_type_sim(vec, obtained, t) \
    diag_unexpected_type(vec, obtained, tipo_simples_new(t))

#define diag_unexpected_type_num(vec, obtained) \
    diag_unexpected_type_msg(vec, obtained, "um valor do tipo inteiro ou real")

void diag_invalid_type_conv(DiagVec *vec, Loc loc, Tipo dst, Tipo src);

// -----------------------------------------------------------------------------

void diag_undefined_ref(DiagVec *vec, Loc loc, StringView name,
        CategoriaSym categoria);

void diag_redeclaration(DiagVec *vec, Loc loc, StringView name,
        CategoriaSym categoria);

void diag_unknown_type(DiagVec *vec, Loc loc, StringView name,
        CategoriaSym categoria);

void diag_out_of_bounds(DiagVec *vec, Loc loc, int tam);

void diag_no_such_field(DiagVec *vec, Loc loc, StringView tipo_name,
        StringView field_name);

// -----------------------------------------------------------------------------

void diag_not_func(DiagVec *vec, Loc loc, StringView name,
        CategoriaSym categoria);

void diag_incomp_redecl(DiagVec *vec, Loc loc, StringView name);

void diag_wrong_arg_count(DiagVec *vec, Loc loc, StringView name,
        int obtained, int expected);

void diag_wrong_return(DiagVec *vec, Loc loc, StringView name,
        Tipo obtained, Tipo expected);

void diag_missing_return(DiagVec *vec, Loc loc, StringView name);

void diag_no_such_arg(DiagVec *vec, Loc loc, StringView func_name,
        StringView param_name);
