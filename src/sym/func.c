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

#include <stdio.h>
#include <stddef.h>
#include <string.h>
#include <stdbool.h>

#include "tipos.h"
#include "sym/func.h"
#include "string/repo.h"
#include "string/view.h"

typedef struct param_bind {
    StringView name;
    Tipo tipo;
    bool ref;
} ParamBind;

#define VEC_impl
#define VEC_name   ParamsVec
#define VEC_type   struct param_bind
#define VEC_(name) params_vec_##name
#include "data/vec.h"

void params_init(Params *params) {
    params_vec_init(&params->vec);
    params->variadic = false;
}

void params_free(Params *params) {
    params_vec_free(&params->vec);
    params_init(params);
}

void params_push(Params *params, StringView name, Tipo tipo, bool ref) {
    ParamBind bind = { .name = name, .tipo = tipo, .ref = ref };
    params_vec_push(&params->vec, bind);
}

bool params_is_ref(const Params *params, int pos) {
    // Seria melhor ter um retorno de erro mais apropriado
    if(!params_vec_exists(&params->vec, pos)) return false;
    return params_vec_get(&params->vec, pos)->ref;
}

Tipo params_get_tipo(const Params *params, int pos) {
    if(!params_vec_exists(&params->vec, pos)) {
        if(params->variadic && pos > 0)
            return tipo_simples_new(TIPO_qualquer);
        return TIPO_INVAL;
    }
    return params_vec_get(&params->vec, pos)->tipo;
}

StringView params_get_name(const Params *params, int pos) {
    if(!params_vec_exists(&params->vec, pos)) return sv_init(NULL, 0);
    return params_vec_get(&params->vec, pos)->name;
}

int params_get_pos(const Params *params, StringView name) {
    for(int i = 0; i < params->vec.count; ++i) {
        StringView param_name = params_vec_get(&params->vec, i)->name;
        if(sv_interned_equals(param_name, name)) return i;
    }
    return -1; // não existe parâmetro com esse nome
}

int params_get_count(const Params *params) {
    return params->vec.count;
}

void params_set_variadic(Params *params) {
    params->variadic = true;
}

bool params_is_variadic(const Params *params) {
    return params->variadic;
}

void params_print(const Params *params) {
    int i;
    for(i = 0; i < params->vec.count; ++i) {
        if(i != 0) printf(", ");
        ParamBind *bind = params_vec_get(&params->vec, i);
        printf("%s: ", SV_fmt(bind->name));
        if(bind->ref) printf("&");
        tipo_print(stdout, bind->tipo);
    }
    if(params->variadic) printf(", *");
}

// -----------------------------------------------------------------------------

void func_data_init(FuncData *f) {
    params_init(&f->params);
    f->impl = false;
}

void func_data_free(FuncData *f) {
    params_free(&f->params);
    func_data_init(f);
}

void func_data_clone(FuncData *dst, const FuncData *src) {
    func_data_init(dst);
    dst->impl = src->impl;
    for(int i = 0; i < src->params.vec.count; ++i) {
        ParamBind bind = {
            .name = src->params.vec.contents[i].name,
            .tipo = src->params.vec.contents[i].tipo,
            .ref = src->params.vec.contents[i].ref,
        };
        params_vec_push(&dst->params.vec, bind);
    }
    dst->params.variadic = src->params.variadic;
}

#define VEC_impl
#define VEC_name      FuncDataVec
#define VEC_type      FuncData
#define VEC_(name)    func_vec_##name
#define VEC_elem_init func_data_init
#define VEC_elem_free func_data_free
#include "data/vec.h"
