/*
Esse arquivo é parte do compilador da linguagem perdiz.
Copyright (C) 2025  Eduardo Antunes S. Vieira <eduardoantunes986@gmail.com>

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include <stdbool.h>
#include <utf8proc.h>

#include "utils/unicode.h"

int unicode_len_utf8(char ch) {
    return utf8proc_utf8class[(utf8proc_uint8_t) ch];
}

utf8_err unicode_get(const char *text, ch32 *c) {
    utf8_err err = utf8proc_iterate((utf8proc_uint8_t*) text, -1, c);
    if(err < 0) return err;
    return 0;
}

int unicode_count(const char *text) {
    int i = 0, count = 0;
    while(text[i] != '\0') {
        i += unicode_len_utf8(text[i]);
        count += 1;
    }
    return count;
}

int unicode_encode_utf8(ch32 c, char enc[5]) {
    int n = utf8proc_encode_char(c, (utf8proc_uint8_t *) enc); // n <= 4
    enc[n] = '\0'; // garante terminação com o caractere nulo
    return n;
}

const char *unicode_error_msg(utf8_err error_code) {
    return utf8proc_errmsg(error_code);
}

bool unicode_alpha(ch32 c) { return utf8proc_category_string(c)[0] == 'L'; }
bool unicode_lower(ch32 c) { return utf8proc_islower(c); }
bool unicode_upper(ch32 c) { return utf8proc_isupper(c); }
