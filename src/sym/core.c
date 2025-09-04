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

#include <stdbool.h>
#include <stdio.h>

#include "def/loc.h"
#include "diag.h"
#include "sym.h"
#include "tipos.h"
#include "sym/func.h"

#include "def/valor.h"
#include "string/view.h"

// Dados armazenados para cada símbolo na tabela
// Categoria, nome e tipo são atributos universais
typedef struct sym_data {
    CategoriaSym cat;
    StringView name;
    Tipo tipo;
    union {
        Valor constant;
        int func; // índice em func_vec
    } as;
} SymData;

#define VEC_impl
#define VEC_name   SymDataVec
#define VEC_type   struct sym_data
#define VEC_(name) sym_data_vec_##name
#include "data/vec.h"

#define VEC_impl
#define VEC_name   SymVec
#define VEC_type   Symbol
#define VEC_(name) sym_vec_##name
#include "data/vec.h"

// -----------------------------------------------------------------------------

void st_init(SymTable *st) {
    sym_data_vec_init(&st->symbols);
    func_vec_init(&st->functions);
    sym_vec_init(&st->public);
}

void st_free(SymTable *st) {
    sym_data_vec_free(&st->symbols);
    func_vec_free(&st->functions);
    sym_vec_free(&st->public);
}

void st_print(const SymTable *st) {
    SymDataVec vec = st->symbols;
    for(Symbol i = 0; i < vec.count; ++i) {
        SymData *sym_data = sym_data_vec_get(&vec, i);
        printf("%2d | %s: ", i, SV_fmt(sym_data->name));

        switch(sym_data->cat) {
        case SYM_ref:
            printf("&");
            // fallthrough
        case SYM_var:
        case SYM_const:
            tipo_print(stdout, sym_data->tipo);
            break;
        case SYM_func:
            printf("função(");
            FuncData *f = func_vec_get(&st->functions, sym_data->as.func);
            params_print(&f->params);
            printf(") ");
            tipo_print(stdout, sym_data->tipo);
            break;
        case SYM_tipo:
            // Assume que é uma estrutura (porque é só o que pode ser
            // nesse momento, e talvez para sempre)
            printf("estrutura { ");
            Fields *fs = tipo_estrutura_fields(sym_data->tipo);
            fields_print(fs);
            printf(" }");
        }
        printf("\n");
    }
}

// -----------------------------------------------------------------------------

// Adiciona um símbolo à tabela, inicializando seus atributos universais
static Symbol st_push(SymTable *st, CategoriaSym cat, StringView name,
        Tipo tipo) {
    SymData bind = { .cat = cat, .name = name, .tipo = tipo };
    return sym_data_vec_push(&st->symbols, bind);
}

Symbol st_push_var(SymTable *st, StringView name, Tipo tipo) {
    return st_push(st, SYM_var, name, tipo);
}

Symbol st_push_ref(SymTable *st, StringView name, Tipo tipo) {
    return st_push(st, SYM_ref, name, tipo);
}

Symbol st_push_const(SymTable *st, StringView name, Tipo tipo,
        Valor val) {
    Symbol id = st_push(st, SYM_const, name, tipo);
    sym_data_vec_get(&st->symbols, id)->as.constant = val;
    return id;
}

Symbol st_push_func(SymTable *st, StringView name, Loc decl_loc) {
    Symbol id = st_push(st, SYM_func, name, tipo_simples_new(TIPO_vazio));
    SymData *data = sym_data_vec_get(&st->symbols, id);
    data->as.func = st->functions.count;
    func_vec_push(&st->functions);
    func_vec_get(&st->functions, data->as.func)->loc = decl_loc;
    return id;
}

Symbol st_push_tipo(SymTable *st, StringView name, Tipo tipo) {
    return st_push(st, SYM_tipo, name, tipo);
}

void st_copy_from(SymTable *dst, const SymTable *src, Symbol sym) {
    SymData *data = &src->symbols.contents[sym];
    Symbol new_sym = st_push(dst, data->cat, data->name, data->tipo);
    SymData *new_data = &dst->symbols.contents[new_sym];
    switch(data->cat) {
    case SYM_const:
        new_data->as.constant = data->as.constant;
        break;
    case SYM_func:
        new_data->as.func = dst->functions.count;
        func_vec_push(&dst->functions);
        func_data_clone(&dst->functions.contents[new_data->as.func],
                &src->functions.contents[data->as.func]);
        break;
    default: break;
    }
}

CategoriaSym st_get_categoria(const SymTable *st, Symbol sym) {
    if(!sym_data_vec_exists(&st->symbols, sym)) return SYM_var; // erro
    return sym_data_vec_get(&st->symbols, sym)->cat;
}

void st_make_public(SymTable *st, Symbol sym) {
    if(!sym_data_vec_exists(&st->symbols, sym)) return;
    sym_vec_push(&st->public, sym);
}

// -----------------------------------------------------------------------------

StringView st_get_name(const SymTable *st, Symbol sym) {
    if(!sym_data_vec_exists(&st->symbols, sym))
        return sv_init(NULL, 0);
    return sym_data_vec_get(&st->symbols, sym)->name;
}

Tipo st_get_tipo(const SymTable *st, Symbol sym) {
    if(!sym_data_vec_exists(&st->symbols, sym))
        return TIPO_INVAL;
    return sym_data_vec_get(&st->symbols, sym)->tipo;
}

void st_set_tipo(SymTable *st, Symbol sym, Tipo tipo) {
    if(!sym_data_vec_exists(&st->symbols, sym)) return;
    sym_data_vec_get(&st->symbols, sym)->tipo = tipo;
}

Valor st_get_const(const SymTable *st, Symbol sym) {
    if(!sym_data_vec_exists(&st->symbols, sym))
        return VALOR_NULO;
    return sym_data_vec_get(&st->symbols, sym)->as.constant;
}

Params *st_get_func_params(SymTable *st, Symbol sym) {
    if(!sym_data_vec_exists(&st->symbols, sym)) return NULL;
    SymData *sym_data = sym_data_vec_get(&st->symbols, sym);
    if(sym_data->cat != SYM_func) return NULL;
    FuncData *f = func_vec_get(&st->functions, sym_data->as.func);
    return &f->params;
}

Loc st_get_func_loc(SymTable *st, Symbol sym) {
    if(!sym_data_vec_exists(&st->symbols, sym)) return NO_LOC;
    SymData *sym_data = sym_data_vec_get(&st->symbols, sym);
    if(sym_data->cat != SYM_func) return NO_LOC;
    FuncData *f = func_vec_get(&st->functions, sym_data->as.func);
    return f->loc;
}

bool st_func_is_impl(SymTable *st, Symbol sym) {
    if(!sym_data_vec_exists(&st->symbols, sym)) return false;
    SymData *sym_data = sym_data_vec_get(&st->symbols, sym);
    if(sym_data->cat != SYM_func) return false;
    FuncData *f = func_vec_get(&st->functions, sym_data->as.func);
    return f->impl;
}

void st_func_set_impl(SymTable *st, Symbol sym) {
    if(!sym_data_vec_exists(&st->symbols, sym)) return;
    SymData *sym_data = sym_data_vec_get(&st->symbols, sym);
    if(sym_data->cat != SYM_func) return;
    FuncData *f = func_vec_get(&st->functions, sym_data->as.func);
    f->impl = true;
}
