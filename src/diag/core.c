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

#include <stdlib.h>

#include "sym.h"
#include "diag.h"

#include "def/loc.h"
#include "string/view.h"

#define VEC_impl
#define VEC_name   DiagVec
#define VEC_type   Diagnostic
#define VEC_(name) diag_vec_##name
#include "data/vec.h"

static int diag_cmp(const void *ptr1, const void *ptr2) {
    const Diagnostic *d1 = ptr1, *d2 = ptr2;
    return loc_compare(d1->loc, d2->loc);
}

void diag_vec_sort(const DiagVec *vec) {
    qsort(vec->contents, vec->count, sizeof(Diagnostic), diag_cmp);
}

bool diag_vec_has_error(const DiagVec *vec) {
    for(int i = 0; i < vec->count; ++i)
        if(vec->contents[i].sev == SEV_error)
            return true;
    return false;
}

// -----------------------------------------------------------------------------

static Diagnostic *diag_push(DiagVec *vec, Loc loc, Severity sev, TipoDiag t) {
    Diagnostic d = { .loc = loc, .sev = sev, .tipo = t };
    int i = diag_vec_push(vec, d);
    return diag_vec_get(vec, i);
}

void diag_message(DiagVec *vec, Loc loc, Severity sev, const char *message) {
    Diagnostic *d = diag_push(vec, loc, sev, DIAG_message);
    d->as.message = message;
}

void diag_message_s(DiagVec *vec, Loc loc, Severity sev,
    const char *message, const char *suggest) {
    Diagnostic *d = diag_push(vec, loc, sev, DIAG_message_s);
    d->as.message_s.message = message;
    d->as.message_s.suggest = suggest;
}

void diag_utf8_error(DiagVec *vec, Loc loc, utf8_err error_code) {
    Diagnostic *d = diag_push(vec, loc, SEV_error, DIAG_utf8_error);
    d->as.utf8_error = error_code;
}

void diag_unrecognized(DiagVec *vec, Loc loc, ch32 unrecognized) {
    Diagnostic *d = diag_push(vec, loc, SEV_error, DIAG_unrecognized);
    d->as.unrecognized = unrecognized;
}

void diag_invalid_escape(DiagVec *vec, Loc loc, ch32 escape_ch) {
    Diagnostic *d = diag_push(vec, loc, SEV_warning, DIAG_invalid_escape);
    d->as.unrecognized = escape_ch;
}

void diag_should_not_be_const(DiagVec *vec, Loc loc, const char *message) {
    Diagnostic *d = diag_push(vec, loc, SEV_warning, DIAG_should_not_be_const);
    d->as.message = message;
}

// -----------------------------------------------------------------------------

void diag_unexpected_tok(DiagVec *vec, Token obtained, TipoToken expected) {
    Diagnostic *d = diag_push(vec, obtained.loc, SEV_error,
            DIAG_unexpected_tok);
    d->as.unexpected_tok.expected = expected;
    d->as.unexpected_tok.obtained = obtained.tipo;
}

void diag_unexpected_tok_var(DiagVec *vec, Token obtained,
    const TipoToken *expected, int num_expected) {
    Diagnostic *d = diag_push(vec, obtained.loc, SEV_error,
            DIAG_unexpected_tok_var);
    d->as.unexpected_tok_var.expected = expected;
    d->as.unexpected_tok_var.num_expected = num_expected;
    d->as.unexpected_tok_var.obtained = obtained.tipo;
}

void diag_unexpected_tok_msg(DiagVec *vec, Token obtained,
                const char *expected_msg) {
    Diagnostic *d = diag_push(vec, obtained.loc, SEV_error,
            DIAG_unexpected_tok_msg);
    d->as.unexpected_tok_msg.expected_msg = expected_msg;
    d->as.unexpected_tok_msg.obtained = obtained.tipo;
}

// -----------------------------------------------------------------------------

void diag_unexpected_type(DiagVec *vec, ExprData obtained, Tipo expected) {
    Diagnostic *d = diag_push(vec, obtained.loc, SEV_error,
            DIAG_unexpected_type);
    d->as.unexpected_type.expected = expected;
    d->as.unexpected_type.obtained = obtained.tipo;
}

void diag_unexpected_type_msg(DiagVec *vec, ExprData obtained,
    const char *expected_msg) {
    Diagnostic *d = diag_push(vec, obtained.loc, SEV_error,
            DIAG_unexpected_type_msg);
    d->as.unexpected_type_msg.expected_msg = expected_msg;
    d->as.unexpected_type_msg.obtained = obtained.tipo;
}

void diag_invalid_type_conv(DiagVec *vec, Loc loc, Tipo dst, Tipo src) {
    Diagnostic *d = diag_push(vec, loc, SEV_error, DIAG_invalid_type_conv);
    d->as.invalid_type_conv.dst = dst;
    d->as.invalid_type_conv.src = src;
}

// -----------------------------------------------------------------------------

void diag_undefined_ref(DiagVec *vec, Loc loc, StringView name,
        CategoriaSym categoria) {
    Diagnostic *d = diag_push(vec, loc, SEV_error, DIAG_undefined_ref);
    d->as.sym_err.name = name;
    d->as.sym_err.cat = categoria;
}

void diag_redeclaration(DiagVec *vec, Loc loc, StringView name,
        CategoriaSym categoria) {
    Diagnostic *d = diag_push(vec, loc, SEV_error, DIAG_redeclaration);
    d->as.sym_err.name = name;
    d->as.sym_err.cat = categoria;
}

void diag_unknown_type(DiagVec *vec, Loc loc, StringView name,
        CategoriaSym categoria) {
    Diagnostic *d = diag_push(vec, loc, SEV_error, DIAG_unknown_type);
    d->as.sym_err.name = name;
    d->as.sym_err.cat = categoria;
}

void diag_out_of_bounds(DiagVec *vec, Loc loc, int tam) {
    Diagnostic *d = diag_push(vec, loc, SEV_error, DIAG_out_of_bounds);
    d->as.out_of_bounds = tam;
}

void diag_no_such_field(DiagVec *vec, Loc loc, StringView tipo_name,
        StringView field_name) {
    Diagnostic *d = diag_push(vec, loc, SEV_error, DIAG_no_such_field);
    d->as.no_such_field.tipo_name = tipo_name;
    d->as.no_such_field.field_name = field_name;
}

// -----------------------------------------------------------------------------

void diag_not_func(DiagVec *vec, Loc loc, StringView name,
        CategoriaSym categoria) {
    Diagnostic *d = diag_push(vec, loc, SEV_error, DIAG_not_func);
    d->as.sym_err.name = name;
    d->as.sym_err.cat = categoria;
}

void diag_incomp_redecl(DiagVec *vec, Loc loc, StringView name) {
    Diagnostic *d = diag_push(vec, loc, SEV_error, DIAG_incomp_redecl);
    d->as.sym_err.name = name;
    d->as.sym_err.cat = SYM_func;
}

void diag_wrong_arg_count(DiagVec *vec, Loc loc, StringView name,
        int obtained, int expected) {
    Diagnostic *d = diag_push(vec, loc, SEV_error, DIAG_wrong_arg_count);
    d->as.wrong_arg_count.name = name;
    d->as.wrong_arg_count.obtained = obtained;
    d->as.wrong_arg_count.expected = expected;
}

void diag_wrong_return(DiagVec *vec, Loc loc, StringView name, Tipo obtained,
        Tipo expected) {
    Diagnostic *d = diag_push(vec, loc, SEV_error, DIAG_wrong_return);
    d->as.wrong_return.name = name;
    d->as.wrong_return.obtained = obtained;
    d->as.wrong_return.expected = expected;
}

void diag_missing_return(DiagVec *vec, Loc loc, StringView name) {
    Diagnostic *d = diag_push(vec, loc, SEV_error, DIAG_missing_return);
    d->as.sym_err.name = name;
    d->as.sym_err.cat = SYM_func;
}

void diag_no_such_arg(DiagVec *vec, Loc loc, StringView func_name,
        StringView param_name) {
    Diagnostic *d = diag_push(vec, loc, SEV_error, DIAG_no_such_arg);
    d->as.no_such_arg.func_name = func_name;
    d->as.no_such_arg.param_name = param_name;
}
