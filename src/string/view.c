#include <string.h>
#include "string/view.h"

StringView sv_init(const char *text, int len) {
    return (StringView) { .text = text, .len = len };
}

bool sv_equals(StringView sv1, StringView sv2) {
    if(sv1.len != sv2.len) return false;
    return memcmp(sv1.text, sv2.text, sv1.len) == 0;
}

StringView sv_from(const char *text) {
    return sv_init(text, strlen(text));
}
