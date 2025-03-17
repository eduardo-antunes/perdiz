#pragma once

#include <stdbool.h>

#include "tokens.h"
#include "scanner.h"
#include "generic_vec.h"

#include "ast/expr.h"
#include "ast/lval.h"
#include "ast/stmt.h"

#include "tipos/core.h"
#include "tipos/arena.h"

#include "strings/repo.h"
#include "diagnostics/vec.h"

#include "symbols/env.h"
#include "symbols/core.h"

// Estado da análise sintática
typedef struct {
    // Referências para estruturas que existem externamente
    StringRepo *strings; // strings internalizadas
    DiagnosticVec *diagnostics; // para emissão diagnósticos
    TipoArena *tipos; // para alocação de tipos

    // Alocadores de memória para expressões, instruções, tipos, etc.
    VecArena vecs;
    ExprArena expressions;
    LvalArena lvalues;
    StmtArena statements;

    ScanState scan;    // estado da análise léxica
    Token current_tok; // token atual (último emitido pelo scanner)
    Env env;           // contexto semântico, i.e. ambiente de amarração
    int loop_depth;    // profundidade de aninhamento de laços
    bool panic;        // estamos em modo de pânico?
} ParseState;

void parse_init(ParseState *p, StringRepo *strings,
        DiagnosticVec *diagnostics, TipoArena *tipos,
        const char *source_code);

// Desaloca a memória associada ao estado da análise sintática, retornando a
// tabela de símbolos produzida na análise
SymTable parse_free(ParseState *p) __attribute((warn_unused_result));

// Processa um programa completo
Stmt *parse_prog(ParseState *p);

// Avança um token no código, ignorando erros léxicos graves
void parse_advance_tok(ParseState *p);

// Checa se o token atual é igual ao esperado, consumindo-o caso seja
bool parse_advance_if(ParseState *p, TipoToken tok);

// Checa se o token atual é igual ao esperado, consumindo-o caso seja e
// retornando falso e reportando um erro caso não seja
bool parse_advance_expect(ParseState *p, TipoToken tok);

// -----------------------------------------------------------------------------

// Processa uma declaração seja, de variável ou constante
Stmt *parse_seja(ParseState *p);

// Processa uma instrução que começa com um identificador, seja ele maiúsculo
// ou não. Engloba atribuições e chamadas de função
Stmt *parse_atrib_or_funcall(ParseState *p);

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

// -----------------------------------------------------------------------------

// Processa um bloco local {}
Stmt *parse_block(ParseState *p);

// Processa um bloco local sem escopo; usado em laços para e em declarações
// de função, cujos escopos se estendem além de {}
Stmt *parse_block_noscope(ParseState *p);

// Processa uma declaração de função
Stmt *parse_func_decl(ParseState *p);

// -----------------------------------------------------------------------------

// Processa uma expressão primária
Expr *parse_primary_expr(ParseState *p, ExprData *data);

// Processa uma referência a um espaço de memória, i.e. acessos a constantes,
// variáveis, posições de vetor, etc. São elementos análogos a expressões,
// possuindo os mesmos metadados
Lval *parse_lvalue(ParseState *p, ExprData *data);

// Processa uma expressão completa
Expr *parse_expr(ParseState *p, ExprData *data);

// -----------------------------------------------------------------------------

// Qualificação da anotação de tipo processada
typedef enum {
    ANOTA_completa = 0,
    ANOTA_parcial,
    ANOTA_ausente,
} TipoAnota;

// Processa uma anotação de tipo, qualificando-a
Tipo parse_tipo(ParseState *p, TipoAnota *anota);
