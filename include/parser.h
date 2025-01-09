#pragma once

#include <stdbool.h>

#include "tokens.h"
#include "scanner.h"

#include "ast/expr/core.h"
#include "ast/stmt/core.h"

#include "tipos/arena.h"
#include "ast/expr/arena.h"
#include "ast/stmt/arena.h"
#include "utils/vec_arena.h"

#include "strings/repo.h"
#include "diagnostics/vec.h"

#include "symbols/env.h"
#include "symbols/core.h"

// Tipos de blocos de instrução
typedef enum {
    BLOCO_global = 0,
    BLOCO_local,
    NUM_BLOCOS,
} TipoBloco;

// Estado da análise sintática
typedef struct {
    // Referências para estruturas que existem externamente
    StringRepo *strings; // strings internalizadas
    DiagnosticVec *diagnostics; // para emissão diagnósticos

    // Alocadores de memória para expressões, instruções, tipos, etc.
    VecArena vecs;
    ExprArena exprs;
    StmtArena stmts;
    TipoArena tipos;

    ScanState scan;    // estado da análise léxica
    Token current_tok; // token atual (último emitido pelo scanner)
    Env env;           // contexto semântico, i.e. ambiente de amarração
    bool panic;        // estamos em modo de pânico?
} ParseState;

// Interface -------------------------------------------------------------------

void parse_init(ParseState *p, StringRepo *strings,
        DiagnosticVec *diagnostics, const char *source_code);

// Desaloca a memória associada ao estado da análise sintática, retornando a
// tabela de símbolos produzida na análise
SymTable parse_free(ParseState *p) __attribute((warn_unused_result));

// Processa um programa completo
Stmt *parse_prog(ParseState *p);

// Sincronização ---------------------------------------------------------------

void parse_sync_global  (ParseState *p);
void parse_sync_local   (ParseState *p);
void parse_sync_escolha (ParseState *p);

// Sincroniza de acordo com o tipo de bloco fornecido
void parse_sync_b(ParseState *p, TipoBloco bloco);

// Instruções ------------------------------------------------------------------

// Processa um bloco de instruções
Stmt *parse_block(ParseState *p, TipoBloco bloco);

// Processa uma declaração seja
Stmt *parse_seja(ParseState *p);

// Processa uma instrução iniciada por identificador
Stmt *parse_ident_stmt(ParseState *p);

// Processa uma estrutura se-senão
Stmt *parse_se(ParseState *p);

// Processa uma estrutura escolha-caso
Stmt *parse_escolha(ParseState *p);

// Expressões ------------------------------------------------------------------

typedef struct {
    Loc loc;
    Tipo tipo;
    bool is_const;
} ExprData;

// Processa uma expressão completa
Expr *parse_expr(ParseState *p, ExprData *data);

// Processa uma expressão de referência a uma variável ou constante
Expr *parse_sym(ParseState *p, ExprData *data);

// Utilitários privados --------------------------------------------------------

// Avança um token
void parse_advance_tok(ParseState *p);

// Processa uma anotação de tipo
Tipo parse_tipo(ParseState *p);
