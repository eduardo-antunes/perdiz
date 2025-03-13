#pragma once

// Definições gerais de diagnósticos. Um diagnóstico é definido por seu tipo,
// localização e severidade; cada tipo específico possui dados adicionais que
// permitem dar uma descrição detalhada do erro ao programador.

#include "utils.h"
#include "tokens.h"
#include "unicode.h"

#include "tipos/core.h"
#include "strings/view.h"

typedef enum {
    SEV_error = 0,
    SEV_warning,
    SEV_hint,
} Severity;

// Definições de diagnósticos específicos --------------------------------------

#define LIST_OF_DIAGNOSTICS \
    X(message)              \
    X(utf8_error)           \
    X(unrecognized)         \
    X(invalid_escape)       \
                            \
    X(unexpected_tok)       \
    X(unexpected_tok_var)   \
    X(unexpected_tok_msg)   \
                            \
    X(unexpected_type)      \
    X(unexpected_type_msg)  \
    X(unexpected_type_sim)  \
    X(unexpected_type_num)  \
                            \
    X(undefined_ref)        \
    X(redeclaration)

typedef enum {
# define X(name) DIAG_##name,
    LIST_OF_DIAGNOSTICS
# undef X
    NUM_DIAGS,
} TipoDiagnostic;

// Vetor de diagnósticos genéricos ---------------------------------------------

typedef struct diag Diagnostic;

typedef struct diag_vec {
    Diagnostic *contents;
    size_t count, capacity;
} DiagnosticVec;

void diagnostic_vec_init(DiagnosticVec *vec);

void diagnostic_vec_free(DiagnosticVec *vec);

// Insere um novo diagnóstico no final, retornando um ponteiro para ele, a fim de
// que seja propriamente inicializado
Diagnostic *diagnostic_vec_push(DiagnosticVec *vec);

// Retorna um ponteiro para o diagnóstico na i-ésima posição
const Diagnostic *diagnostic_vec_get(const DiagnosticVec *vec, size_t i);

// Remove o diagnóstico final
void diagnostic_vec_pop(DiagnosticVec *vec);

// Retorna o tamanho do vetor
size_t diagnostic_vec_size(const DiagnosticVec *vec);

// Ordena os diagnósticos do vetor pela sua localização
void diagnostic_vec_sort(const DiagnosticVec *vec);

// Funções para emissão de diagnósticos concretos ------------------------------

void diag_message(DiagnosticVec *vec, Loc loc, Severity sev,
    const char *message);

void diag_message_s(DiagnosticVec *vec, Loc loc, Severity sev,
    const char *message, const char *suggestion);

void diag_utf8_error(DiagnosticVec *vec, Loc loc, utf8_err error_code);

void diag_unrecognized(DiagnosticVec *vec, Loc loc, ch32 unrecognized);

void diag_invalid_escape(DiagnosticVec *vec, Loc loc, ch32 escape_ch);

void diag_unexpected_tok(DiagnosticVec *vec, Token obtained,
    TipoToken expected);

void diag_unexpected_tok_var(DiagnosticVec *vec, Token obtained,
    const TipoToken *expected, size_t num_expected);

void diag_unexpected_tok_msg(DiagnosticVec *vec, Token obtained,
    const char *expected_msg);

void diag_unexpected_type(DiagnosticVec *vec, ExprData obtained, Tipo expected);

void diag_unexpected_type_msg(DiagnosticVec *vec, ExprData obtained,
    const char *message);

void diag_unexpected_type_sim(DiagnosticVec *vec, ExprData obtained,
    TipoSimples expected);

void diag_unexpected_type_num(DiagnosticVec *vec, ExprData obtained);

void diag_undefined_ref(DiagnosticVec *vec, Loc loc, StringView name,
        bool is_const);

void diag_redeclaration(DiagnosticVec *vec, Loc loc, StringView name,
        bool is_const);

// Estruturas auxiliares de uso interno ----------------------------------------

typedef struct {
    const char *msg, *suggestion;
} Message;

typedef struct {
    StringView name;
    bool is_const;
} SymbolErr;

typedef struct {
    TipoToken expected, obtained;
} UnexpectedTok;

typedef struct {
    const TipoToken *expected;
    size_t num_expected;
    TipoToken obtained;
} UnexpectedTokVar;

typedef struct {
    const char *expected_msg;
    TipoToken obtained;
} UnexpectedTokMsg;

typedef struct {
    Tipo expected, obtained;
} UnexpectedType;

typedef struct {
    const char *message;
    Tipo obtained;
} UnexpectedTypeMsg;

typedef struct {
    Tipo obtained;
    TipoSimples expected;
} UnexpectedTypeSim;
