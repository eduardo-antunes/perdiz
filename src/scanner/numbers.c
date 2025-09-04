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

#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>

#include "scanner.h"
#include "def/tokens.h"

// Processa a parte decimal de números reais
static double decimal_part(ScanState *s) {
    double dec = 0, div = 1;
    while(scan_peek(s) != END) {
        char ch = scan_peek(s);
        if(ch == '_') {
            // Underlines são permitidos e ignorados aqui também
            scan_advance(s);
            continue;
        }
        if(!isdigit(ch)) break;
        dec = dec * 10 + (ch - '0');
        div *= 10;
        scan_advance(s);
    }
    return dec / div;
}

// Processa tokens inteiros e reais
Token scan_number(ScanState *s) {
    int32_t num = 0;
    bool ok = true;
    while(ok && scan_peek(s) != END) {
        char ch = scan_peek(s);
        switch(ch) {
        case '.':
            scan_advance(s);
            s->val.real = (double) num + decimal_part(s);
            return scan_mktok(s, TOK_real);
        case '_': break; // underlines permitidos e ignorados
        default:
            if(isdigit(ch)) num = num * 10 + (ch - '0');
            else ok = false;
        }
        if(ok) scan_advance(s);
    }
    s->val.inteiro = num;
    return scan_mktok(s, TOK_inteiro);
}
