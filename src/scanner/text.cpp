#include <cctype>
#include <sstream>
#include <string_view>
using std::string_view;

#include "str.h"
#include "tokens.h"
#include "scanner.h"
#include "utf8-utils.h"

#include "diagnostics/scanner.h"
using namespace scan_diag;

// Processa um token de texto literal (string)
Token Scanner::text_token() {
    std::ostringstream text;
    Loc loc = current_loc();

    bool juxtaposing = true, esc;
    while(juxtaposing) {
        advance(); // consome aspa abrindo
        char ch = peek();
        while(ch != '\"' && ch != '\r' && ch != '\n' && ch != END) {
            // Checa se o caractere é uma sequência de escape e o interpreta caso
            // isso seja verdade. Senão, simplesmente adiciona o caractere UTF-8
            // como é (o que envolve alguma ginástica)
            if(ch == '\\') {
                ch = escape(esc);
                if(!esc) {
                    // Começa com contrabarra, mas não é uma sequência de escape.
                    // Simplesmente ignoramos a contrabarra e seguimos em frente
                    advance();
                    ch = peek();
                    continue;
                }
                text << ch;
            } else {
                auto len = utf8::len(ch);
                for(decltype(len) i = 0; i < len; ++i)
                    text << start_[length_ + i];
                advance();
            }
            ch = peek();
        }
        if(ch != '\"') {
            // Literal de texto foi aberto, mas não foi fechado (._.)
            texto_ = NO_STR; // inválido
            report<bad_text>(current_loc());
            return make_token(TOK_TEXTO);
        }
        advance(); // consome aspa fechando
        // Na lógica da justaposição, dois literais de texto em sequência (i.e.
        // com apenas espaço em branco entre eles) são tratados como um só
        loc.extend_to(current_loc());
        skip_useless();
        if((ch = peek()) != '\"')
            juxtaposing = false;
    }
    texto_ = strings_.get(text.str());
    return make_token(TOK_TEXTO, loc);
}

// Interpreta uma sequência de escape em uma string
char Scanner::escape(bool &is_escape) {
    // No momento, todas as sequências suportadas são muito simples, e é bem
    // possível que continuem dessa forma, a fim de manter a simplicidade da
    // linguagem. Quando uma sequência não reconhecida é fornecida, o '\' é
    // simplesmente ignorado e um aviso é emitido
    char ch = 0;
    is_escape = true;
    int start_col = end_col_;
    const char *start = &start_[length_];
    advance(); // consome '\'
    switch(peek()) {
        case '0':  ch = '\0'; break;
        case 'n':  ch = '\n'; break;
        case 'r':  ch = '\r'; break;
        case 't':  ch = '\t'; break;
        case '\\': ch = '\\'; break;
        case '\"': ch = '\"'; break;
        case '\'': ch = '\''; break;
        default: is_escape = false;
    }
    if(is_escape) advance(); // consome o caractere remanescente da sequência
    else {
        Loc loc = { line_, start_col, end_col_ - start_col + 1 };
        string_view e = string_view(start, start + utf8::len(peek()) + 1);
        report<fake_escape_sequence>(loc, e);
    }
    return ch;
}
