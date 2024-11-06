#include "tokens.h"
#include "scanner.h"
#include <cctype>

// Processa um token numérico, inteiro ou real
Token Scanner::number_token() {
    int num = 0;
    bool ok = true;
    while(ok && peek() != END) {
        char ch = peek();
        switch(ch) {
            case '.':
                advance();
                real_ = static_cast<double>(num) + decimal_part();
                return make_token(TOK_REAL);
            case '_': break; // underlines permitidos e ignorados
            default:
                if(isdigit(ch)) num = num * 10 + (ch - '0');
                else ok = false;
        }
        if(ok) advance();
    }
    integral_ = num;
    return make_token(TOK_INTEIRO);
}

// Processa a parte decimal de um token numérico real
double Scanner::decimal_part() {
    double dec = 0, div = 1;
    while(peek() != END) {
        char ch = peek();
        if(ch == '_') {
            // Underlines são permitidos e ignorados aqui também
            advance();
            continue;
        }
        if(!isdigit(ch)) break;
        dec = dec * 10 + (ch - '0');
        div *= 10;
        advance();
    }
    return dec / div;
}
