#pragma once

#include <stdbool.h>

#include "tokens.h"
#include "scanner.h"

#include "ast/expr/core.h"
#include "ast/expr/arena.h"

#include "ast/lval/core.h"
#include "ast/lval/arena.h"

#include "ast/stmt/core.h"
#include "ast/stmt/arena.h"

#include "tipos/arena.h"
#include "utils/vec_arena.h"

#include "strings/repo.h"
#include "diagnostics/vec.h"

#include "symbols/env.h"
#include "symbols/core.h"

// Estado da análise sintática
typedef struct {
    // Referências para estruturas que existem externamente
    StringRepo *strings; // strings internalizadas
    DiagnosticVec *diagnostics; // para emissão diagnósticos

    // Alocadores de memória para expressões, instruções, tipos, etc.
    VecArena vecs;
    ExprArena expressions;
    LvalArena lvalues;
    StmtArena statements;
    TipoArena tipos;

    ScanState scan;    // estado da análise léxica
    Token current_tok; // token atual (último emitido pelo scanner)
    Env env;           // contexto semântico, i.e. ambiente de amarração
    bool panic;        // estamos em modo de pânico?
    int loop_depth;    // profundidade de aninhamento de laços
} ParseState;

void parse_init(ParseState *p, StringRepo *strings,
        DiagnosticVec *diagnostics, const char *source_code);

// Desaloca a memória associada ao estado da análise sintática, retornando a
// tabela de símbolos produzida na análise
SymTable parse_free(ParseState *p) __attribute((warn_unused_result));

// Processa um programa completo
Stmt *parse_prog(ParseState *p);

// Avança um token no código, ignorando erros léxicos graves
void parse_advance_tok(ParseState *p);

// -----------------------------------------------------------------------------

// Processa uma declaração seja, de variável ou constante
Stmt *parse_seja(ParseState *p);

// Processa uma instrução que começa com um identificador, seja ele maiúsculo
// ou não. Engloba atribuições e chamadas de função
Stmt *parse_ident_stmt(ParseState *p);

// Processa uma cadeia condicional se-senão
Stmt *parse_se_senao(ParseState *p);

// Processa uma estrutura condicional escolha-caso
Stmt *parse_escolha(ParseState *p);

// Processa um laço enquanto
Stmt *parse_enquanto(ParseState *p);

// -----------------------------------------------------------------------------

// Processa o bloco global
Stmt *parse_block_global(ParseState *p);

// Processa um bloco local, entre {}
Stmt *parse_block_local(ParseState *p);

// Processa um bloco local de laço, permitindo o uso das instruções pare e
// continue. Ajusta o nível de aninhamento de laços
Stmt *parse_block_loop(ParseState *p);

// Sincroniza em um bloco global
void parse_sync_global(ParseState *p);

// Sincroniza em um bloco local
void parse_sync_local(ParseState *p);

// -----------------------------------------------------------------------------

typedef struct {
    Loc loc;
    Tipo tipo;
    bool is_const;
} ExprData;

// Processa uma expressão primária
Expr *parse_primary_expr(ParseState *p, ExprData *data);

// Processa uma referência a um espaço de memória, i.e. acessos a constantes,
// variáveis, posições de vetor, etc. São elementos análogos a expressões,
// possuindo os mesmos metadados
Lval *parse_lvalue(ParseState *p, ExprData *data);

// Processa uma expressão completa
Expr *parse_expr(ParseState *p, ExprData *data);

// Processa uma anotação de tipo
Tipo parse_tipo(ParseState *p);
