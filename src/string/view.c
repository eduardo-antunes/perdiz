#include <string.h>
#include "string/view.h"

StringView sv_init(const char *text, size_t length) {
    return (StringView) { .text = text, .length = length };
}

bool sv_equals(StringView sv1, StringView sv2) {
    if(sv1.length != sv2.length) return false;
    return memcmp(sv1.text, sv2.text, sv1.length) == 0;
}

StringView sv_from(const char *text) {
    return sv_init(text, strlen(text));
}
