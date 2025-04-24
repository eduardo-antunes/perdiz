#pragma once

#include <stdbool.h>

#include "tipos.h"
#include "tokens.h"
#include "scanner.h"

#include "sym/env.h"
#include "sym/core.h"
#include "ast/core.h"

#include "utils.h"
#include "diag/vec.h"
#include "string/repo.h"

// Estado da análise sintática
typedef struct {
    StringRepo *strings;
    DiagVec *diagnostics;

    TipoArena tipos; // arena de alocação de tipos
    int loop_depth;  // profundidade de aninhamento de laços atual
    SymbolId func;   // símbolo da função sendo processada
    Env env;         // contexto semântico, i.e. ambiente de amarração
    Ast ast;         // árvore sintática abstrata em construção

    ScanState scan;    // estado da análise léxica
    Token current_tok; // cache do token atual (para lookahead)
    Token next_tok;    // cache do próximo token (necessário às vezes)
    bool panic;        // estamos em modo de pânico?
} ParseState;

// Resultado da análise sintática
typedef struct {
    TipoArena tipos;
    SymTable symbols;
    Ast ast;
} ParseResult;

void parse_init(ParseState *p, StringRepo *str, DiagVec *diags);

void parse_free(ParseState *p);

void parse_result_free(ParseResult *res);

// Processa um programa completo, retornando sua AST, símbolos e tipos
ParseResult parse_prog(ParseState *p, const char *source_code);

// -----------------------------------------------------------------------------

// Avança um token no código, ignorando erros léxicos graves
void parse_advance_tok(ParseState *p);

// Checa se o token atual é igual ao esperado, consumindo-o caso seja
bool parse_advance_if(ParseState *p, TipoToken tok);

// Checa se o token atual é igual ao esperado, consumindo-o caso seja e
// retornando falso e reportando um erro caso não seja
bool parse_advance_expect(ParseState *p, TipoToken tok);

// -----------------------------------------------------------------------------

// Processa uma declaração seja, de variável ou constante
Stmt *parse_seja(ParseState *p, bool global);

// Processa uma atribuição ou chamada de função (instrução)
Stmt *parse_atrib_or_call(ParseState *p);

// Processa uma cadeia condicional se-senão
Stmt *parse_se_senao(ParseState *p);

// Processa uma estrutura condicional escolha-caso
Stmt *parse_escolha(ParseState *p);

// Processa um laço enquanto
Stmt *parse_enquanto(ParseState *p);

// Processa um laço para
Stmt *parse_para(ParseState *p);

// Processa uma instrução chega (válida em laços apenas)
Stmt *parse_chega(ParseState *p);

// Processa uma instrução próximo (válida em laços apenas)
Stmt *parse_proximo(ParseState *p);

// Processa um retorno de função
Stmt *parse_retorne(ParseState *p);

// Processa uma declaração de estrutura
Stmt *parse_estrutura(ParseState *p);

// -----------------------------------------------------------------------------

// Processa um bloco local {}
Stmt *parse_block(ParseState *p);

// Processa um bloco local sem escopo; usado em laços para e em declarações
// de função, cujos escopos se estendem além das chaves
Stmt *parse_block_noscope(ParseState *p);

// Processa uma declaração de função
Stmt *parse_func_decl(ParseState *p);

// -----------------------------------------------------------------------------

// Processa um literal de estrutura
Expr *parse_estrutura_expr(ParseState *p, ExprData *data, SymbolId sym);

// Processa uma expressão primária
Expr *parse_primary_expr(ParseState *p, ExprData *data);

// Processa uma expressão completa
Expr *parse_expr(ParseState *p, ExprData *data);

// -----------------------------------------------------------------------------

// Processa uma referência a um espaço de memória, i.e. acessos a constantes,
// variáveis, posições de vetor, etc. São elementos análogos a expressões,
// possuindo os mesmos metadados
Lval *parse_lval(ParseState *p, ExprData *data);

// Processa uma chamada de função. O ponteiro data pode ser nulo; isso é
// conveniente ao encontrar uma instrução de chamada
FunCall parse_call(ParseState *p, ExprData *data);

// Qualificação da anotação de tipo processada
typedef struct {
    Loc loc;
    enum {
        ANOTA_completa = 0,
        ANOTA_parcial,
        ANOTA_ausente,
    } anota;
} TipoData;

// Processa uma anotação de tipo, opcionalmente precedida por ':'
Tipo parse_tipo(ParseState *p, TipoData *data);

// Processa uma anotação de tipo sem ':' (útil em conversões)
Tipo parse_tipo_nocolon(ParseState *p, TipoData *data);
