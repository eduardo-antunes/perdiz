#include "tokens.h"
#include "scanner.h"
#include "utf8-utils.h"

#include "diagnostics/scanner.h"
using namespace scan_diag;

// Analisa o código a partir da última posição e gera um único token,
// avançando o scanner no processo. É a função principal do Scanner
Token Scanner::get_token() {
    skip_useless();
    start_ = &start_[length_];
    col_ = end_col_;
    length_ = 0;

    Token_t tok;
    bool ok = true;
    char ch = peek();
    switch(ch) {
        case '(': tok = accept(TOK_OPEN_PAREN);  break;
        case ')': tok = accept(TOK_CLOSE_PAREN); break;
        case '[': tok = accept(TOK_OPEN_SQUARE);  break;
        case ']': tok = accept(TOK_CLOSE_SQUARE); break;
        case '{': tok = accept(TOK_OPEN_CURLY);  break;
        case '}': tok = accept(TOK_CLOSE_CURLY); break;
        case ';': tok = accept(TOK_SEMI);        break;
        case ',': tok = accept(TOK_COMMA);       break;
        case '+': tok = accept(TOK_PLUS);        break;
        case '-': tok = accept(TOK_MINUS);       break;
        case '*': tok = accept(TOK_STAR);        break;
        case '%': tok = accept(TOK_PERCENT);     break;

        case '/': tok = accept2(TOK_SLASH,   '/', TOK_DSLASH);     break;
        case '<': tok = accept2(TOK_LESS,    '=', TOK_LESS_EQ);    break;
        case '>': tok = accept2(TOK_GREATER, '=', TOK_GREATER_EQ); break;
        case '=': tok = accept2(TOK_EQUAL,   '=', TOK_EQUAL_EQ);   break;
        case '!': tok = accept2(TOK_ERROR,   '=', TOK_BANG_EQ);    break;

        case '"': return text_token();
        case END: tok = TOK_END; break;
        default: ok = false;
    }
    if(ok) return make_token(tok); // todos os casos simples aqui
    if(isdigit(ch)) return number_token();

    ch32 c = peek32();
    if(c == '_' || isalpha(c))
        return word_token(c);

    advance();
    report<unrecognized>(current_loc(), peek_text());
    return make_token(TOK_ERROR);
}

// Retorna o codepoint válido atual
ch32 Scanner::peek32() {
    ch32 c = END;
    bool first = true;
    utf8::error_t err;
    while(peek() != END) {
        // Caso haja um trecho do código-fonte incorretamente codificado,
        // esse trecho é ignorado e um erro de codificação é produzido. Esse
        // erro, até onde sei, é muito raro
        err = utf8::get_ch32(&start_[length_], &c);
        if(err >= 0) break;
        if(first) {
            first = false;
            report<bad_utf8>(current_loc(), err);
        }
        length_ += 1;
    }
    return c;
}

// Avança o scanner para o próximo codepoint, retornando o seu primeiro byte
// na codificação utf-8 (útil ao lidar com ascii)
char Scanner::advance() {
    if(peek() == END)
        return END;
    char ch = peek();
    length_ += utf8::len(start_[length_]);
    end_col_ += 1;
    return ch;
}

// Consome o próximo caractere e retorna o tipo dado
Token_t Scanner::accept(Token_t tok) {
    advance();
    return tok;
}

// Caso o próximo caractere seja igual a ch, consome-o e emite um token do tipo
// B; do contrário, emite um do tipo A ("padrão")
Token_t Scanner::accept2(Token_t a, char ch, Token_t b) {
    advance();
    if(peek() == ch) {
        advance();
        return b;
    }
    return a;
}

// Descarta todos os caracteres não significativos à frente
void Scanner::skip_useless() {
    char ch = peek();
    bool comment = false, dos = false;
    while(comment || isspace(ch) || ch == '#') {
        switch(ch) {
            case '\n':
                // Quebra de linha (UNIX) ou sufixo (DOS)
                if(!dos) line_ += 1;
                end_col_ = 0;
                comment = false;
                dos = false;
                break;
            case '\r':
                // Quebra de linha (MAC) ou prefixo (DOS)
                line_ += 1;
                end_col_ = 0;
                comment = false;
                dos = true;
                break;
            case '#':
                // Inicia comentário
                comment = true;
                dos = false;
                break;
            default:
                dos = false;
        }
        advance();
        ch = peek();
    }
}
