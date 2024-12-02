#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <assert.h>
#include <stdbool.h>

#include "memory/utils.h"
#include "utils/strings.h"

StringView string_view_from_raw(const char *text, size_t length) {
    return (StringView) { .text = text, .length = length };
}

StringView string_view_init(const char *text) {
    // NOTA o caractere nulo NÃO É INCLUÍDO no tamanho
    return (StringView) { .text = text, .length = strlen(text) };
}

StringView string_view_copy(StringView source) {
    char *text = reallocate(NULL, source.length, sizeof(char));
    memcpy(text, source.text, source.length);
    return (StringView) { .text = text, .length = source.length };
}

bool string_view_equal(StringView sv1, StringView sv2) {
    if(sv1.length != sv2.length) return false;
    for(size_t i = 0; i < sv1.length; ++i)
        if(sv1.text[i] != sv2.text[i])
            return false;
    return true;
}

bool string_view_endswith_newline(StringView sv) {
    if(sv.length == 0) return false;
    size_t i = sv.length - 1;
    if(i > 0 && sv.text[i] == '\0') i -= 1;
    return sv.text[i] == '\n' || sv.text[i] == '\r';
}

void string_view_fprint(FILE *out, StringView sv) {
    size_t n = fwrite(sv.text, sizeof(char), sv.length, out);
    assert(n == sv.length && "[?] Algo deu errado na escrita");
}

void string_view_print(StringView sv) {
    string_view_fprint(stdout, sv);
}

// -----------------------------------------------------------------------------

#define INITIAL_CAP   32
#define GROWTH_FACTOR 2

void string_init(String *str) {
    str->text = NULL;
    str->length = str->capacity = 0;
}

void string_free(String *str) {
    free_mem(str->text);
    string_init(str);
}

void string_push(String *str, char ch) {
    if(str->length + 1 > str->capacity) {
        size_t cap = (str->capacity == 0) ?
            INITIAL_CAP : str->capacity * GROWTH_FACTOR;
        str->text = reallocate(str->text, cap, sizeof(char));
    }
    str->text[str->length++] = ch;
}

void string_push_n(String *str, const char *text, int n) {
    string_push_view(str, (StringView) { .text = text, .length = n });
}

void string_push_str(String *str, const char *text) {
    string_push_view(str, string_view_init(text));
}

void string_push_view(String *str, StringView source) {
    // Pode melhorar para preferir alocações maiores em vez de várias alocações
    // pequenas ao inserir uma grande quantidade de caracteres
    while(str->length + source.length > str->capacity) {
        size_t cap = (str->capacity == 0) ?
            INITIAL_CAP : str->capacity * GROWTH_FACTOR;
        str->text = reallocate(str->text, cap, sizeof(char));
        str->capacity = cap;
    }
    for(int i = 0; i < source.length; ++i)
        str->text[str->length + i] = source.text[i];
    str->length += source.length;
}

#undef INITIAL_CAP
#undef GROWTH_FACTOR

StringView string_view_from(String str) {
    return (StringView) { .text = str.text, .length = str.length };
}
