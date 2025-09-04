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

// Definições básicas sobre símbolos, a representação interna utilizada pelo
// compilador para definições criadas pelo usuário e amarradas a
// identificadores. Símbolos são mantidos em uma tabela e são, portanto,
// manipulados pelo seu ID nessa tabela

#include <stddef.h>

#include "tipos.h"
#include "def/valor.h"

#include "sym/func.h"
#include "string/view.h"

typedef int Symbol; // symbol ID
#define NO_SYMBOL (Symbol)(-1) // indicação de erro

// Categorias válidas de símbolos na tabela
// Cada uma possui uma função específica de inserção
typedef enum {
    SYM_var,
    SYM_ref,
    SYM_const,
    SYM_func,
    SYM_tipo,
} CategoriaSym;

#define VEC_decl
#define VEC_name   SymDataVec
#define VEC_type   struct sym_data
#define VEC_(name) sym_data_vec_##name
#include "data/vec.h"

#define VEC_decl
#define VEC_name   SymVec
#define VEC_type   Symbol
#define VEC_(name) sym_vec_##name
#include "data/vec.h"

typedef struct {
    SymDataVec symbols;    // dados sobre os símbolos
    FuncDataVec functions; // dados extras associados a funções
    SymVec public;         // lista de símbolos públicos
} SymTable;

void st_init(SymTable *st);
void st_free(SymTable *st);
void st_print(const SymTable *st);

// Insere todos os dados de um símbolo vindo de uma tabela externa
void st_copy_from(SymTable *dst, const SymTable *src, Symbol sym);

// Insere uma nova variável na tabela
Symbol st_push_var(SymTable *st, StringView name, Tipo tipo);

// Insere uma nova referência na tabela
Symbol st_push_ref(SymTable *st, StringView name, Tipo tipo);

// Insere uma nova constante na tabela
Symbol st_push_const(SymTable *st, StringView name, Tipo tipo, Valor val);

// Insere uma nova função (com retorno, parâmetros e corpo vazios) na tabela
Symbol st_push_func(SymTable *st, StringView name, Loc decl_loc);

// Insere uma nova declaração de tipo na tabela
Symbol st_push_tipo(SymTable *st, StringView name, Tipo tipo);

// Retorna a categoria do símbolo
CategoriaSym st_get_categoria(const SymTable *st, Symbol sym);

// Torna um símbolo público (assumindo que ele é atualmente privado)
void st_make_public(SymTable *st, Symbol sym);

// -----------------------------------------------------------------------------

StringView st_get_name(const SymTable *st, Symbol sym);

Tipo st_get_tipo(const SymTable *st, Symbol sym);

void st_set_tipo(SymTable *st, Symbol sym, Tipo tipo);

Valor st_get_const(const SymTable *st, Symbol sym);

Params *st_get_func_params(SymTable *st, Symbol sym);

Loc st_get_func_loc(SymTable *st, Symbol sym);

bool st_func_is_impl(SymTable *st, Symbol sym);

void st_func_set_impl(SymTable *st, Symbol sym);
