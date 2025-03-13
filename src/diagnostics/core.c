#include <assert.h>
#include <stdlib.h>

#include "memory.h"
#include "diagnostics.h"

// Definição de um dignóstico genérico -----------------------------------------

typedef struct diag {
    Loc loc;
    Severity severity;
    TipoDiagnostic tipo;

    union {
        Message message;
        utf8_err utf8_error;
        ch32 unrecognized; // usado para unrecognized e invalid_escape
        SymbolErr sym_err; // erros relacionados a símbolos

        UnexpectedTok    unexpected_tok;
        UnexpectedTokVar unexpected_tok_var;
        UnexpectedTokMsg unexpected_tok_msg;

        UnexpectedType    unexpected_type;
        UnexpectedTypeMsg unexpected_type_msg;
        UnexpectedTypeSim unexpected_type_sim;
        Tipo              unexpected_type_num; // esperava numérico
    } as;
} Diagnostic;

// Implementação do vetor de diagnósticos --------------------------------------

void diagnostic_vec_init(DiagnosticVec *vec) {
    vec->contents = NULL;
    vec->count = vec->capacity = 0;
}

void diagnostic_vec_free(DiagnosticVec *vec) {
    free_mem(vec->contents);
    diagnostic_vec_init(vec);
}

#define INITIAL_CAP   16
#define GROWTH_FACTOR 2

Diagnostic *diagnostic_vec_push(DiagnosticVec *vec) {
    if(vec->count + 1 > vec->capacity) {
        size_t cap = (vec->capacity == 0) ?
            INITIAL_CAP : vec->capacity * GROWTH_FACTOR;
        vec->contents = reallocate(vec->contents, cap, sizeof(Diagnostic));
        vec->capacity = cap;
    }
    return &vec->contents[vec->count++];
}

#undef INITIAL_CAP
#undef GROWTH_FACTOR

const Diagnostic *diagnostic_vec_get(const DiagnosticVec *vec, size_t i) {
    if(i >= vec->count) return NULL;
    return &vec->contents[i];
}

void diagnostic_vec_pop(DiagnosticVec *vec) {
    vec->count -= 1;
}

size_t diagnostic_vec_size(const DiagnosticVec *vec) {
    return vec->count;
}

// Compara diagnósticos por sua localização
static int compare_diagnostics(const void *ptr1, const void *ptr2) {
    const Diagnostic *d1 = ptr1, *d2 = ptr2;
    return loc_compare(d1->loc, d2->loc);
}

void diagnostic_vec_sort(const DiagnosticVec *vec) {
    qsort(vec->contents, vec->count, sizeof(Diagnostic), compare_diagnostics);
}

// -----------------------------------------------------------------------------

// Inicializa os atributos básicos de um diagnóstico após adicioná-lo ao vetor
static Diagnostic *diag_push(DiagnosticVec *vec, Loc loc, Severity severity,
        TipoDiagnostic tipo) {
    Diagnostic *d = diagnostic_vec_push(vec);
    d->loc = loc;
    d->severity = severity;
    d->tipo = tipo;
    return d;
}

void diag_message(DiagnosticVec *vec, Loc loc, Severity sev,
        const char *message) {
    Diagnostic *d = diag_push(vec, loc, sev, DIAG_message);
    d->as.message.msg = message;
    d->as.message.suggestion = NULL;
}

void diag_message_s(DiagnosticVec *vec, Loc loc, Severity sev,
    const char *message, const char *suggestion) {
    Diagnostic *d = diag_push(vec, loc, sev, DIAG_message);
    d->as.message.msg = message;
    d->as.message.suggestion = suggestion;
}

void diag_utf8_error(DiagnosticVec *vec, Loc loc, utf8_err error_code) {
    Diagnostic *d = diag_push(vec, loc, SEV_error, DIAG_utf8_error);
    d->as.utf8_error = error_code;
}

void diag_unrecognized(DiagnosticVec *vec, Loc loc, ch32 unrecognized) {
    Diagnostic *d = diag_push(vec, loc, SEV_error, DIAG_unrecognized);
    d->as.unrecognized = unrecognized;
}

void diag_invalid_escape(DiagnosticVec *vec, Loc loc, ch32 escape_ch) {
    Diagnostic *d = diag_push(vec, loc, SEV_warning, DIAG_invalid_escape);
    d->as.unrecognized = escape_ch;
}

// -----------------------------------------------------------------------------

void diag_unexpected_tok(DiagnosticVec *vec, Token obtained,
        TipoToken expected) {
    Diagnostic *d = diag_push(vec, obtained.loc, SEV_error,
            DIAG_unexpected_tok);
    d->as.unexpected_tok = (UnexpectedTok) {
        .expected = expected,
        .obtained = obtained.tipo,
    };
}

void diag_unexpected_tok_var(DiagnosticVec *vec, Token obtained,
    const TipoToken *expected, size_t num_expected) {
    Diagnostic *d = diag_push(vec, obtained.loc, SEV_error,
            DIAG_unexpected_tok_var);
    d->as.unexpected_tok_var = (UnexpectedTokVar) {
        .expected = expected,
        .num_expected = num_expected,
        .obtained = obtained.tipo,
    };
}

void diag_unexpected_tok_msg(DiagnosticVec *vec, Token obtained,
                const char *expected_msg) {
    Diagnostic *d = diag_push(vec, obtained.loc, SEV_error,
            DIAG_unexpected_tok_msg);
    d->as.unexpected_tok_msg = (UnexpectedTokMsg) {
        .expected_msg = expected_msg,
        .obtained = obtained.tipo,
    };
}

// -----------------------------------------------------------------------------

void diag_unexpected_type(DiagnosticVec *vec, ExprData obtained, Tipo expected) {
    Diagnostic *d = diag_push(vec, obtained.loc, SEV_error,
            DIAG_unexpected_type);
    d->as.unexpected_type = (UnexpectedType) {
        .expected = expected,
        .obtained = obtained.tipo,
    };
}

void diag_unexpected_type_msg(DiagnosticVec *vec, ExprData obtained,
    const char *message) {
    Diagnostic *d = diag_push(vec, obtained.loc, SEV_error,
            DIAG_unexpected_type_msg);
    d->as.unexpected_type_msg = (UnexpectedTypeMsg) {
        .message = message,
        .obtained = obtained.tipo,
    };
}

void diag_unexpected_type_sim(DiagnosticVec *vec, ExprData obtained,
    TipoSimples expected) {
    Diagnostic *d = diag_push(vec, obtained.loc, SEV_error,
            DIAG_unexpected_type_sim);
    d->as.unexpected_type_sim = (UnexpectedTypeSim) {
        .expected = expected,
        .obtained = obtained.tipo,
    };
}

void diag_unexpected_type_num(DiagnosticVec *vec, ExprData obtained) {
    Diagnostic *d = diag_push(vec, obtained.loc, SEV_error,
            DIAG_unexpected_type_num);
    d->as.unexpected_type_num = obtained.tipo;
}

// -----------------------------------------------------------------------------

void diag_undefined_ref(DiagnosticVec *vec, Loc loc, StringView name,
        bool is_const) {
    Diagnostic *d = diag_push(vec, loc, SEV_error, DIAG_undefined_ref);
    d->as.sym_err.name = name;
    d->as.sym_err.is_const = is_const;
}

void diag_redeclaration(DiagnosticVec *vec, Loc loc, StringView name,
        bool is_const) {
    Diagnostic *d = diag_push(vec, loc, SEV_error, DIAG_redeclaration);
    d->as.sym_err.name = name;
    d->as.sym_err.is_const = is_const;
}
