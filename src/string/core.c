#include <stddef.h>
#include <string.h>

#include "utils/memory.h"
#include "string/core.h"
#include "string/view.h"

void string_init(String *str) {
    str->text = NULL;
    str->len = str->capacity = 0;
}

void string_free(String *str) {
    free_mem(str->text);
    string_init(str);
}

#define INITIAL_CAP   32
#define GROWTH_FACTOR 2

void string_push(String *str, char ch) {
    if(str->len + 1 > str->capacity) {
        str->capacity = (str->capacity == 0) ?
            INITIAL_CAP : str->capacity * GROWTH_FACTOR;
        str->text = realloc_mem(str->text, str->capacity, sizeof(char));
    }
    str->text[str->len++] = ch;
}

void string_push_n(String *str, const char *src, int n) {
    if(str->len + n > str->capacity) {
        int cap = (str->capacity == 0) ? INITIAL_CAP
            : str->capacity * GROWTH_FACTOR;
        while(str->len + n > cap) cap *= GROWTH_FACTOR;
        str->text = realloc_mem(str->text, cap, sizeof(char));
        str->capacity = cap;
    }
    memcpy(&str->text[str->len], src, n);
    str->len += n;
}

#undef INITIAL_CAP
#undef GROWTH_FACTOR

StringView string_get_view(String str) {
    return sv_init(str.text, str.len);
}
