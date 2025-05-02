#include "tipos.h"
#include "fields.h"
#include "memory.h"

#include <stdio.h>
#include <stddef.h>

#include "string/repo.h"
#include "string/view.h"

typedef struct field_bind {
    StringView name;
    Tipo tipo;
} FieldBind;

void fields_init(Fields *fs) {
    fs->contents = NULL;
    fs->count = fs->capacity = 0;
}

void fields_free(Fields *fs) {
    free_mem(fs->contents);
    fields_init(fs);
}

#define INITIAL_CAP   8
#define GROWTH_FACTOR 2

void fields_push(Fields *fs, StringView name, Tipo tipo) {
    if(fs->count + 1 > fs->capacity) {
        size_t cap = (fs->capacity == 0) ? INITIAL_CAP
            : GROWTH_FACTOR * fs->capacity;
        fs->contents = reallocate(fs->contents, cap, sizeof(FieldBind));
        fs->capacity = cap;
    }
    fs->contents[fs->count++] = (FieldBind) { .name = name, .tipo = tipo };
}

#undef INITIAL_CAP
#undef GROWTH_FACTOR

FieldId fields_resolve(const Fields *fs, StringView name) {
    for(size_t i = 0; i < fs->count; ++i)
        if(sv_interned_equals(name, fs->contents[i].name))
            return (FieldId) i;
    return NO_FIELD;

}

StringView fields_get_name(const Fields *fs, FieldId id) {
    if(id < 0 || id >= fs->count) return sv_init(NULL, 0);
    return fs->contents[id].name;
}

Tipo fields_get_tipo(const Fields *fs, FieldId id) {
    if(id < 0 || id >= fs->count) return TIPO_INVAL;
    return fs->contents[id].tipo;
}

void fields_print(const Fields *fs) {
    for(size_t i = 0; i < fs->count; ++i) {
        if(i != 0) printf(", ");
        printf(SV_FMT " ", SV_ARG(fs->contents[i].name));
        tipo_print(stdout, fs->contents[i].tipo);
    }
}
