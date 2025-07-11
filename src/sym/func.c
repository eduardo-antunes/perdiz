#include <stddef.h>
#include <stdbool.h>
#include <stdio.h>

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
#define VEC_name   Params
#define VEC_type   struct param_bind
#define VEC_(name) params_vec_##name
#include "data/vec.h"

void params_push(Params *params, StringView name, Tipo tipo, bool ref) {
    ParamBind bind = { .name = name, .tipo = tipo, .ref = ref };
    params_vec_push(params, bind);
}

bool params_is_ref(const Params *params, int pos) {
    // Seria melhor ter um retorno de erro mais apropriado
    if(!params_vec_exists(params, pos)) return false;
    return params_vec_get(params, pos)->ref;
}

Tipo params_get_tipo(const Params *params, int pos) {
    if(!params_vec_exists(params, pos)) return TIPO_INVAL;
    return params_vec_get(params, pos)->tipo;
}

StringView params_get_name(const Params *params, int pos) {
    if(!params_vec_exists(params, pos)) return sv_init(NULL, 0);
    return params_vec_get(params, pos)->name;
}

int params_get_pos(const Params *params, StringView name) {
    for(int i = 0; i < params->count; ++i) {
        StringView param_name = params_vec_get(params, i)->name;
        if(sv_interned_equals(param_name, name)) return i;
    }
    return -1; // não existe parâmetro com esse nome
}

void params_print(const Params *params) {
    for(int i = 0; i < params->count; ++i) {
        if(i != 0) printf(", ");
        ParamBind *bind = params_vec_get(params, i);
        printf("%s: ", SV_fmt(bind->name));
        if(bind->ref) printf("&");
        tipo_print(stdout, bind->tipo);
    }
}

// -----------------------------------------------------------------------------

void func_data_init(FuncData *f) {
    params_vec_init(&f->params);
    f->impl = false;
}

void func_data_free(FuncData *f) {
    params_vec_free(&f->params);
    func_data_init(f);
}

void func_data_clone(FuncData *dst, const FuncData *src) {
    func_data_init(dst);
    dst->impl = src->impl;
    for(int i = 0; i < src->params.count; ++i) {
        ParamBind bind = {
            .name = src->params.contents[i].name,
            .tipo = src->params.contents[i].tipo,
            .ref = src->params.contents[i].ref,
        };
        params_vec_push(&dst->params, bind);
    }
}

#define VEC_impl
#define VEC_name      FuncDataVec
#define VEC_type      FuncData
#define VEC_(name)    func_vec_##name
#define VEC_elem_init func_data_init
#define VEC_elem_free func_data_free
#include "data/vec.h"
