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
