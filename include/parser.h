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

#include <stdbool.h>

#include "ast.h"
#include "config.h"
#include "sym.h"
#include "diag.h"
#include "tipos.h"
#include "scanner.h"

#include "sym/env.h"
#include "string/repo.h"
#include "string/view.h"

#include "def/attr.h"
#include "def/tokens.h"
#include "def/prog_desc.h"

// Estado da análise sintática
typedef struct {
    const Config *config;
    StringRepo *strings;
    DiagVec *diags;

    TipoArena tipos; // arena de alocação de tipos
    Env env; // contexto semântico, i.e. ambiente de amarração
    Ast ast; // árvore sintática abstrata em construção

    bool panic;     // estamos em modo de pânico?
    int loop_depth; // profundidade de aninhamento de laços atual
    Symbol func;    // símbolo da função sendo processada

    ScanState scan; // estado da análise léxica
    Token current_tok; // cache do token atual (para lookahead)
} ParseState;

void parse_init(ParseState *p, const Config *config, StringRepo *str,
        DiagVec *diags, const char *source);
void parse_free(ParseState *p);

// Importa os símbolos públicos de uma tabela de símbolos dada
void parse_include(ParseState *p, const SymTable *tab);

// Processa o programa dado na inicialização por completo
ProgramDesc parse_prog(ParseState *p);

// -----------------------------------------------------------------------------

typedef void *(*ParseFn)(ParseState *, void *); // função de parsing genérica

// Avança um token no código, ignorando erros léxicos graves
void parse_advance_tok(ParseState *p);

// Checa se o token atual é igual ao esperado, consumindo-o caso seja
bool parse_advance_if(ParseState *p, TipoToken tok);

// Checa se o token atual é igual ao esperado, consumindo-o caso seja e
// retornando falso e reportando um erro caso não seja
bool parse_advance_expect(ParseState *p, TipoToken tok);

// Processa um identificador apenas. Equivale ao token fictício "ID"
// na especificação formal da gramática
StringView parse_id(ParseState *p, bool *is_const);

// Idêntico a parse_id, mas usa a mensagem de erro dada
StringView parse_id_msg(ParseState *p, bool *is_const, const char *err_msg);

// Processa código entre delimitadores, invocando parse_contents em seu
// conteúdo. O ponteiro userdata é passado para parse_contents, e seu valor
// de retorno é retransmitido. Se uma localização for dada, as posições dos
// delimitadores são acrescidas a ela
void *parse_delims(ParseState *p, TipoToken open_delim, TipoToken close_delim,
        ParseFn parse_contents, void *userdata, Loc *loc,
        const char *err_msg);

// Processa uma lista com um separador, invocando parse_elem em cada elemento.
// O ponteiro userdata é passado para parse_elem, e seu valor de retorno, caso
// nulo, faz com que parse_list retorne false. Se uma localização for dada,
// as posições dos separadores são acrescidas a ela
bool parse_list(ParseState *p, TipoToken sep, TipoToken end,
        ParseFn parse_elem, void *userdata, Loc *loc);

// -----------------------------------------------------------------------------

// Processa um bloco local entre chaves
Stmt *parse_block(ParseState *p, StmtData *data);

// Processa um bloco local sem um escopo associado
Stmt *parse_block_noscope(ParseState *p, StmtData *data);

// Processa um bloco local na estrutura escolha com sintaxe especial,
// isto é, delimitado por ':' e 'pare' (estilo C)
Stmt *parse_block_escolha(ParseState *p, StmtData *data, bool padrao);

// Processa uma declaração seja, de variável ou constante
Stmt *parse_seja(ParseState *p, bool global, StmtData *data);

// Processa uma atribuição ou chamada de função
// Ambos começam com um identificador, por isso a junção
Stmt *parse_atrib_func(ParseState *p, StmtData *data);

// Processa uma cadeia condicional se-senão
Stmt *parse_se_senao(ParseState *p, StmtData *data);

// Processa uma estrutura condicional escolha-caso
Stmt *parse_escolha(ParseState *p, StmtData *data);

// Processa um laço enquanto
Stmt *parse_enquanto(ParseState *p, StmtData *data);

// Processa um laço para (qualquer variante)
Stmt *parse_para(ParseState *p, StmtData *data);

// Processa uma instrução pare
Stmt *parse_pare(ParseState *p, StmtData *data);

// Processa uma instrução continue
Stmt *parse_continue(ParseState *p, StmtData *data);

// -----------------------------------------------------------------------------

// Processa um retorno de função
Stmt *parse_retorne(ParseState *p, StmtData *data);

// Processa uma declaração de função
Stmt *parse_func_decl(ParseState *p, StmtData *data);

// Processa uma declaração de estrutura
Stmt *parse_estrut_decl(ParseState *p, StmtData *data);

// -----------------------------------------------------------------------------

// Processa um literal vetorial
Expr *parse_vetor(ParseState *p, ExprData *data);

// Processa um literal de estrutura. O símbolo dado deve referir-se ao tipo
Expr *parse_estrut(ParseState *p, ExprData *data, Symbol sym);

// Processa um lvalue
Lval *parse_lval(ParseState *p, ExprData *data);

// Processa uma expressão primária
Expr *parse_primary_expr(ParseState *p, ExprData *data);

// Processa uma expressão completa
Expr *parse_expr(ParseState *p, ExprData *data);

// Processa uma expressão completa opcional
Expr *parse_optexpr(ParseState *p, ExprData *data);

// -----------------------------------------------------------------------------

// Para manter o parser LL(1) seguindo a especificação sintática, devemos em
// alguns momentos processar um identificador e então inspecionar o token
// seguinte, a fim de decidir como interpretar a entrada. Isso cria a
// necessidade das funções abaixo, que continuam um certo processamento a
// partir do ponto em que um identificador foi consumido. Em todos eles, o
// campo data deve ser previamente preenchido com dados pertinentes ao
// identificador, e name deve ser o seu valor textual

// Processa uma chamada de função
Call parse_func(ParseState *p, ExprData *data, StringView name);

// Processa um lvalue
Lval *parse_lval_with(ParseState *p, ExprData *data, StringView name);

// Processa uma expressão primária
Expr *parse_primary_expr_with(ParseState *p, ExprData *data, StringView name);

// Processa uma expressão completa
Expr *parse_expr_with(ParseState *p, ExprData *data, StringView name);

// -----------------------------------------------------------------------------

// Processa apenas um tipo (obrigatório)
Tipo parse_apenas_tipo(ParseState *p, Loc *loc);

// Processa apenas um tipo (opcional)
// Caso o tipo tenha sido omitido, retorna tipo vazio
// Caso um erro tenha ocorrido, retorna tipo inválido
Tipo parse_opt_tipo(ParseState *p, Loc *loc);

// Processa uma anotação de tipo opcional, precedida por :
Tipo parse_tipo(ParseState *p, Loc *loc);

// Processa uma anotação de tipo de parâmetro de função. O operador de
// referência é aceito e variáveis podem ser usadas para especificar o
// tamanho de vetores
Tipo parse_tipo_param(ParseState *p, Loc *loc, bool *is_ref);
