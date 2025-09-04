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

#include "tipos.h"
#include "string/view.h"
#include "string/repo.h"
#include "tipos/fields.h"

typedef struct field_bind {
    StringView name;
    Tipo tipo;
} FieldBind;

#define VEC_impl
#define VEC_name   Fields
#define VEC_type   FieldBind
#define VEC_(name) fields_vec_##name
#include "data/vec.h"

void fields_push(Fields *fs, StringView name, Tipo tipo) {
    FieldBind bind = { .name = name, .tipo = tipo };
    fields_vec_push(fs, bind);
}

Field fields_resolve(const Fields *fs, StringView name) {
    for(int i = 0; i < fs->count; ++i) {
        StringView field_name = fields_vec_get(fs, i)->name;
        if(sv_interned_equals(field_name, name)) return (Field) i;
    }
    return NO_FIELD;
}

StringView fields_get_name(const Fields *fs, Field id) {
    if(!fields_vec_exists(fs, id)) return sv_init(NULL, 0);
    return fields_vec_get(fs, id)->name;
}

Tipo fields_get_tipo(const Fields *fs, Field id) {
    if(!fields_vec_exists(fs, id)) return TIPO_INVAL;
    return fields_vec_get(fs, id)->tipo;
}

void fields_print(const Fields *fs) {
    for(int i = 0; i < fs->count; ++i) {
        if(i != 0) printf(", ");
        FieldBind *bind = fields_vec_get(fs, i);
        printf("%s: ", SV_fmt(bind->name));
        tipo_print(stdout, bind->tipo);
    }
}
