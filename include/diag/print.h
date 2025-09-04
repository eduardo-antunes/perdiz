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

#include "diag.h"
#include "def/tokens.h"

#define eprintf(...) fprintf(stderr, __VA_ARGS__)
#define eputc(ch) fputc(ch, stderr)

// Tipos de diagnósticos que possuem sugestão (mensagem secundária)
#define LIST_diags_s       \
    X(message_s)           \
    X(should_not_be_const) \
    X(unexpected_tok)      \
    X(unexpected_tok_var)  \
    X(unexpected_tok_msg)  \
    X(unknown_type)        \
    X(out_of_bounds)       \
    X(wrong_arg_count)     \
    X(wrong_return)        \
    X(missing_return)      \
    X(unexpected_type)     \
    X(unexpected_type_msg) \
    X(invalid_type_conv)

#define X(name) void diag_##name##_print(const Diagnostic *d);
LIST_diags
#undef X

#define X(name) void diag_##name##_suggest(const Diagnostic *d);
LIST_diags_s
#undef X

// Imprime um token de maneira apropriada para um diagnóstico
void token_eprint(TipoToken tok);

// Imprime os diagnósticos no vetor dado de forma legível
void diag_vec_print(const DiagVec *vec, const char *filename,
    const char *source);
