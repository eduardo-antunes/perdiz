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

#include "ast.h"
#include "diag.h"
#include "parser.h"

#include "string/repo.h"
#include "string/view.h"
#include "sym.h"
#include "sym/env.h"
#include "def/attr.h"
#include "def/tokens.h"
#include "def/prog_desc.h"
#include "sym/func.h"
#include "tipos.h"

// Processa uma instrução do bloco global
static Stmt *global_stmt(ParseState *p) {
    Stmt *stmt;
    StmtData data; // não é usado
    switch(p->current_tok.tipo) {
    case TOK_seja      : stmt = parse_seja(p, true, &data);  break;
    case TOK_funcao    : stmt = parse_func_decl(p, &data);   break;
    case TOK_estrutura : stmt = parse_estrut_decl(p, &data); break;
    case TOK_open_curly:
        // Um bloco solto no código é um erro, mas pode ser analisado
        diag_unexpected_tok_msg(p->diags, p->current_tok,
                "uma declaração qualquer");
        stmt = parse_block(p, &data);
        break;
    default:
        if(!p->panic) diag_unexpected_tok_msg(p->diags,
                p->current_tok, "uma declaração qualquer");
        p->panic = true;
        return NULL;
    }
    while(p->current_tok.tipo == TOK_semi) parse_advance_tok(p);
    return stmt;
}

// Sincronização no bloco global
static void global_sync(ParseState *p) {
    while(p->panic) {
        switch(p->current_tok.tipo) {
        case TOK_estrutura:
        case TOK_open_curly:
        case TOK_funcao:
        case TOK_end:
            p->panic = false;
            break;
        default:
            parse_advance_tok(p);
        }
    }
}

// Verifica se a função início existe
static void check_inicio(ParseState *p) {
    StringView name = string_repo_get(p->strings, sv_from("início"));
    Symbol sym = env_resolve(&p->env, name);
    if(sym == NO_SYMBOL || env_get_categoria(&p->env, sym) != SYM_func) {
        diag_message(p->diags, NO_LOC, SEV_error,
                "não foi declarada uma função início");
        return;
    }

    Params *params = env_get_func_params(&p->env, sym);
    Loc inicio_loc = env_get_func_loc(&p->env, sym);
    if(!tipo_contains_s(TIPO_inteiro, env_get_tipo(&p->env, sym))
            || params_get_count(params) != 0)
        diag_message_s(p->diags, inicio_loc, SEV_error,
                "assinatura incorreta da função início",
                "Ela deve ter retorno inteiro e não receber parâmetros");
}

ProgramDesc parse_prog(ParseState *p) {
    parse_advance_tok(p); // inicializa cache de token atual
    PtrVec *statements = ast_vec_new(&p->ast);
    while(p->current_tok.tipo != TOK_end) {
        Stmt *s = global_stmt(p);
        if(s == NULL) {
            global_sync(p);
            continue;
        }
        ptr_vec_push(statements, s);
        global_sync(p);
    }
    check_inicio(p);
    p->ast.root = stmt_block_noscope_new(&p->ast, statements);

    ProgramDesc prog;
    program_desc_init(&prog, p->ast, env_move_symbols(&p->env), p->tipos);
    // Essas chamadas de inicialização são essenciais para "limpar" o estado do
    // parser, garantindo que ele não guarde nenhuma referência às estruturas que
    // são aqui retornadas. Isso previne que elas sejam desalocadas pelo parser ao
    // chamar parser_free, de modo que possam continuar a ser utilizadas externamente
    tipo_arena_init(&p->tipos);
    ast_init(&p->ast);
    return prog;
}
