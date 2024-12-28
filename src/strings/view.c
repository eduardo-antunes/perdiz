#include <stddef.h>
#include <stdbool.h>
#include <string.h>

#include "memory.h"
#include "strings/view.h"

StringView string_view_from_parts(const char *text, size_t len) {
    return (StringView) { .text = text, .len = len };
}

StringView string_view_init(const char *text) {
    return string_view_from_parts(text, strlen(text));
}

StringView string_view_copy(StringView source) {
    char *text = get_new_array(source.len, char);
    memcpy(text, source.text, source.len);
    return string_view_from_parts(text, source.len);
}

bool string_view_equal(StringView sv1, StringView sv2) {
    if(sv1.len != sv2.len) return false;
    for(size_t i = 0; i < sv1.len; ++i)
        if(sv1.text[i] != sv2.text[i])
            return false;
    return true;
}

bool string_view_interned_eq(StringView sv1, StringView sv2) {
    return sv1.text == sv2.text;
}

bool string_view_endswith_newline(StringView sv) {
    if(sv.len == 0) return false;
    size_t i = sv.len - 1;
    if(i > 0 && sv.text[i] == '\0') i -= 1;
    return sv.text[i] == '\n' || sv.text[i] == '\r';
}
