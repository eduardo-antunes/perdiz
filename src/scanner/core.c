#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>

#include "loc.h"
#include "tokens.h"
#include "scanner.h"
#include "unicode.h"

#include "diag/core.h"
#include "string/repo.h"
#include "string/view.h"

void scan_init(ScanState *s, StringRepo *str, DiagVec *diags) {
    s->strings = str;
    s->diagnostics = diags;
    scan_set_source(s, NULL);
}

void scan_set_source(ScanState *s, const char *source_code) {
    s->start = source_code;
    s->length = 0;
    s->line = 1;
    s->col = s->end_col = 1;
}

// -----------------------------------------------------------------------------

static Token tok1(ScanState *s, TipoToken t1) {
    scan_advance(s);
    return scan_make_token(s, t1);
}

static Token tok2(ScanState *s, TipoToken t1,
        char c2, TipoToken t2) {
    scan_advance(s);
    TipoToken tok = t1;
    if(scan_peek(s) == c2) { scan_advance(s); tok = t2; }
    return scan_make_token(s, tok);
}

static Token tok3(ScanState *s, TipoToken t1,
        char c2, TipoToken t2, char c3, TipoToken t3) {
    scan_advance(s);
    TipoToken tok = t1;
    if(scan_peek(s) == c2) { scan_advance(s); tok = t2; }
    else if(scan_peek(s) == c3) { scan_advance(s); tok = t3; }
    return scan_make_token(s, tok);
}

Token scan_get_token(ScanState *s) {
    if(s->start == NULL) return scan_make_token(s, TOK_end);
    scan_sync(s); // avançamos para o início do próximo token
    char ch = scan_peek(s);
    switch(ch) {
        case '(': return tok1(s, TOK_open_paren);
        case ')': return tok1(s, TOK_close_paren);
        case '[': return tok1(s, TOK_open_square);
        case ']': return tok1(s, TOK_close_square);
        case '{': return tok1(s, TOK_open_curly);
        case '}': return tok1(s, TOK_close_curly);
        case '&': return tok1(s, TOK_ampersand);
        case ';': return tok1(s, TOK_semi);
        case ',': return tok1(s, TOK_comma);
        case '.': return tok1(s, TOK_dot);
        case ':': return tok1(s, TOK_colon);
        case '+': return tok1(s, TOK_plus);
        case '*': return tok1(s, TOK_star);
        case '^': return tok1(s, TOK_caret);
        case '%': return tok1(s, TOK_percent);

        case '-': return tok2(s, TOK_minus,   '>', TOK_right_arrow);
        case '/': return tok2(s, TOK_slash,   '/', TOK_dslash);
        case '>': return tok2(s, TOK_greater, '=', TOK_greater_eq);
        case '=': return tok2(s, TOK_equal,   '=', TOK_equal_eq);
        case '!': return tok2(s, TOK_erro,    '=', TOK_bang_eq);
        case '<': return tok3(s, TOK_less,
                          '=', TOK_less_eq,
                          '-', TOK_left_arrow);

        case '"' : return scan_text_literal(s);
        case '\'': return scan_char_literal(s);
        case END : return scan_make_token(s, TOK_end);
    }
    if(isdigit(ch)) return scan_number(s); // literais numéricos

    // Identificadores ou palavras reservadas
    ch32 c = scan_peek32(s);
    if(ch == '_' || unicode_alpha(c))
        return scan_identifier(s, c);

    // Erro: caractere não reconhecido
    scan_advance(s); // consome o caractere
    diag_unrecognized(s->diagnostics, scan_loc(s), c);
    return scan_make_token(s, TOK_erro);
}

// -----------------------------------------------------------------------------

StringView scan_get_text(const ScanState *s) {
    return sv_init(s->start, s->length);
}

void scan_advance(ScanState *s) {
    char ch = scan_peek(s);
    if(ch == END) return;
    s->length += unicode_len_utf8(ch);
    s->end_col += 1;
}

char scan_peek(const ScanState *s) {
    return s->length[s->start];
}

ch32 scan_peek32(ScanState *s) {
    ch32 c = END;
    utf8_err err;
    bool first = true;
    while(scan_peek(s) != END) {
        // Caso haja um trecho do código-fonte incorretamente codificado,
        // esse trecho é ignorado e um erro é reportado
        err = unicode_get(&s->start[s->length], &c);
        if(err >= 0) break;
        if(first) {
            first = false;
            diag_utf8_error(s->diagnostics, scan_loc(s), err);
        }
        s->length += 1;
    }
    return c;
}

Loc scan_loc(const ScanState *s) {
    return loc_from_parts(s->line, s->col, s->end_col - s->col);
}

Token scan_make_token(const ScanState *s, TipoToken tok) {
    return (Token) { .tipo = tok, .loc = scan_loc(s) };
}

size_t scan_sync(ScanState *s) {
    size_t count = 0;
    char ch = scan_peek(s);
    bool comment = false, dos = false, line_break = false;
    while(comment || isspace(ch) || ch == '#') {
        switch(ch) {
            case '\n':
                // Quebra de linha (UNIX) ou sufixo (DOS)
                if(!dos) {
                    s->line += 1;
                    line_break = true;
                }
                s->end_col = 0;
                comment = false;
                dos = false;
                break;
            case '\r':
                // Quebra de linha (MAC) ou prefixo (DOS)
                s->line += 1;
                line_break = true;
                s->end_col = 0;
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
        if(!line_break) count += 1;
        scan_advance(s);
        ch = scan_peek(s);
    }
    s->start = &s->start[s->length];
    s->col = s->end_col;
    s->length = 0;
    return count;
}
