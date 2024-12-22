#pragma once

#include <stdbool.h>

#include "tokens.h"
#include "scanner.h"
#include "strings/repo.h"

#include "tipos/arena.h"
#include "ast/expr/arena.h"
#include "ast/expr/core.h"

#include "symbols/env.h"
#include "diagnostics/vec.h"

// Metadados de uma expressão
typedef struct {
    Loc loc;
    Tipo tipo;
    bool is_const;
} ExprData;

// Estado da análise sintática
typedef struct {
    // Alocadores de memória para estruturas de dados variadas
    ExprArena expr_ar;
    TipoArena tipo_ar;
    StringRepo *strings;

    // Contexto léxico. É necessário manter um cache do token atual
    ScanState scan;
    Token current_tok;

    Env env; // contexto semântico, i.e. ambiente de amarração
    DiagnosticVec *diagnostics; // para emissão diagnósticos

    bool panic; // estamos em modo de pânico?
    bool error; // ocorreu um erro?
} ParseState;

// Interface -------------------------------------------------------------------

void parse_init(ParseState *p, StringRepo *strings,
        DiagnosticVec *diagnostics);

void parse_free(ParseState *p);

// Processa um programa completo
Expr *parse_prog(ParseState *p, const char *source_code);

// Utilitários privados --------------------------------------------------------

// Avança um token
void parse_advance_tok(ParseState *p);

// Sincroniza o parser, para recuperação de erros (modo de pânico)
void parse_sync(ParseState *p);

// Processa uma expressão completa
Expr *parse_expr(ParseState *p, ExprData *data);

// Processa uma expressão de referência a uma variável ou constante
Expr *sym_expr(ParseState *p, ExprData *data);
