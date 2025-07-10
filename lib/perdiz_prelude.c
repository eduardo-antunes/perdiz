#include <stdio.h>
#include <utf8proc.h>
#include "perdiz_prelude.h"

#define ESC "\033"
#define COLOR_reset ESC "[0m"
#define COLOR_red ESC "[0;31m"

void __perdiz_erro(const char *msg) {
    fprintf(stderr, COLOR_red "[!] Erro de execução: " COLOR_reset "%s\n", msg);
    exit(64);
}

// -----------------------------------------------------------------------------

size_t __perdiz_len_utf8(__perdiz_texto texto, size_t i) {
    char ch = texto.text[i];
    return utf8proc_utf8class[(utf8proc_uint8_t) ch];
}

__perdiz_carac __perdiz_getch32(__perdiz_texto texto, size_t i) {
    __perdiz_carac ch;
    const char *ptr = &texto.text[i];
    utf8proc_ssize_t err = utf8proc_iterate((utf8proc_uint8_t*) ptr, -1, &ch);
    if(err < 0) __perdiz_erro(utf8proc_errmsg(err));
    return ch;
}

#undef ESC
#undef COLOR_reset
#undef COLOR_red
