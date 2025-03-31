#include <stddef.h>
#include <string.h>

#include "memory.h"
#include "string/core.h"
#include "string/view.h"

void string_init(String *str) {
    str->text = NULL;
    str->length = str->capacity = 0;
}

void string_free(String *str) {
    free_mem(str->text);
    string_init(str);
}

#define INITIAL_CAP   32
#define GROWTH_FACTOR 2

void string_push(String *str, char ch) {
    if(str->length + 1 > str->capacity) {
        size_t cap = (str->capacity == 0) ?
            INITIAL_CAP : str->capacity * GROWTH_FACTOR;
        str->text = reallocate(str->text, cap, sizeof(char));
    }
    str->text[str->length++] = ch;
}

void string_push_n(String *str, const char *src, size_t n) {
    if(str->length + n > str->capacity) {
        size_t cap = (str->capacity == 0) ? INITIAL_CAP
            : str->capacity * GROWTH_FACTOR;
        while(str->length + n > cap)
            cap *= GROWTH_FACTOR;
        str->text = reallocate(str->text, cap, sizeof(char));
        str->capacity = cap;
    }
    memcpy(&str->text[str->length], src, n);
    str->length += n;
}

#undef INITIAL_CAP
#undef GROWTH_FACTOR

StringView string_get_view(String str) {
    return sv_init(str.text, str.length);
}
