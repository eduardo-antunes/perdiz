#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>

#include "tokens.h"
#include "scanner.h"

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
    uint64_t num = 0;
    bool ok = true;
    while(ok && scan_peek(s) != END) {
        char ch = scan_peek(s);
        switch(ch) {
            case '.':
                scan_advance(s);
                s->last_real = (double) num + decimal_part(s);
                return scan_make_token(s, TOK_real);
            case '_': break; // underlines permitidos e ignorados
            default:
                if(isdigit(ch)) num = num * 10 + (ch - '0');
                else ok = false;
        }
        if(ok) scan_advance(s);
    }
    s->last_integral = num;
    return scan_make_token(s, TOK_inteiro);
}
