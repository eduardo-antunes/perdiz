#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <assert.h>
#include <stdbool.h>

#include "memory.h"
#include "strings/core.h"
#include "strings/view.h"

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
        size_t cap = (str->capacity == 0) ?
            INITIAL_CAP : str->capacity * GROWTH_FACTOR;
        str->text = reallocate(str->text, cap, sizeof(char));
    }
    str->text[str->len++] = ch;
}

void string_push_n(String *str, const char *text, int n) {
    string_push_view(str, (StringView) { .text = text, .len = n });
}

void string_push_str(String *str, const char *text) {
    string_push_view(str, string_view_init(text));
}

void string_push_view(String *str, StringView source) {
    // Pode melhorar para preferir alocações maiores em vez de várias alocações
    // pequenas ao inserir uma grande quantidade de caracteres
    while(str->len + source.len > str->capacity) {
        size_t cap = (str->capacity == 0) ?
            INITIAL_CAP : str->capacity * GROWTH_FACTOR;
        str->text = reallocate(str->text, cap, sizeof(char));
        str->capacity = cap;
    }
    for(int i = 0; i < source.len; ++i)
        str->text[str->len + i] = source.text[i];
    str->len += source.len;
}

#undef INITIAL_CAP
#undef GROWTH_FACTOR

StringView string_get_view(String str) {
    return string_view_from_parts(str.text, str.len);
}
