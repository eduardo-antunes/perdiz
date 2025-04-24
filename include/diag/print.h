#pragma once

#include "tokens.h"
#include "diag/vec.h"
#include "diag/core.h"

#define eprintf(...) fprintf(stderr, __VA_ARGS__)
#define eputc(ch) fputc(ch, stderr)

// Tipos de diagnósticos que possuem sugestão (mensagem secundária)
#define LIST_OF_DIAGS_S    \
    X(message_s)           \
    X(should_not_be_const) \
    X(unexpected_tok)      \
    X(unexpected_tok_var)  \
    X(unexpected_tok_msg)  \
    X(unknown_type)        \
    X(out_of_bounds)       \
    X(wrong_arg_count)     \
    X(wrong_return)        \
    X(unexpected_type)     \
    X(unexpected_type_msg) \
    X(invalid_type_conv)

#define X(name) void diag_##name##_print(const Diagnostic *d);
LIST_OF_DIAGS
#undef X

#define X(name) void diag_##name##_suggest(const Diagnostic *d);
LIST_OF_DIAGS_S
#undef X

// Imprime um token de maneira apropriada para um diagnóstico
void token_eprint(TipoToken tok);

// Imprime os diagnósticos no vetor dado de forma legível
void diag_vec_print(const DiagVec *vec, const char *filename,
    const char *source);
