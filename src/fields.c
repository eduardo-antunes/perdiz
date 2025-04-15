#include "tipos.h"
#include "fields.h"
#include "memory.h"

#include "string/view.h"
#include <stddef.h>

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
