#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>

#include "tokens.h"
#include "scanner.h"
#include "unicode.h"

#include "utils/generic_vec.h"
#include "utils/string_repo.h"
#include "utils/strings.h"

#include "diagnostics.h"
#include "diags/lexical.h"

// Útil para tokens que começam da mesma forma
static TipoToken accept(ScanState *s, TipoToken a, char ch, TipoToken b) {
    scan_advance(s);
    return scan_peek(s) == ch ? b : a;
}

// Interface pública -----------------------------------------------------------

void scan_init(ScanState *s, const char *source_code,
        StringRepo *strings, GenericVec *diagnostics) {
    s->strings = strings;
    s->diagnostics = diagnostics;
    s->start = source_code;
    s->length = 0;
    s->line = s->col = s->end_col = 1;
}

Token scan_get_token(ScanState *s) {
    scan_sync(s); // vamos para o começo do próximo token

    TipoToken tok;
    bool ok = true;
    char ch = scan_peek(s);
    switch(ch) {
        case '(': tok = TOK_open_paren;   break;
        case ')': tok = TOK_close_paren;  break;
        case '[': tok = TOK_open_square;  break;
        case ']': tok = TOK_close_square; break;
        case '{': tok = TOK_open_curly;   break;
        case '}': tok = TOK_close_curly;  break;
        case ';': tok = TOK_semi;         break;
        case ',': tok = TOK_comma;        break;
        case '+': tok = TOK_plus;         break;
        case '-': tok = TOK_minus;        break;
        case '*': tok = TOK_star;         break;
        case '%': tok = TOK_percent;      break;

        case '/': tok = accept(s, TOK_slash,   '/', TOK_dslash);     break;
        case '<': tok = accept(s, TOK_less,    '=', TOK_less_eq);    break;
        case '>': tok = accept(s, TOK_greater, '=', TOK_greater_eq); break;
        case '=': tok = accept(s, TOK_equal,   '=', TOK_equal_eq);   break;
        case '!': tok = accept(s, TOK_erro,    '=', TOK_bang_eq);    break;

        case '"': return scan_text_literal(s);
        case END: tok = TOK_end; break;
        default: ok = false;
    }
    if(ok) {
        scan_advance(s); // consome o caractere
        return scan_make_token(s, tok);
    }
    if(isdigit(ch)) return scan_number(s); // números

    // Identificadores / palavras reservadas
    ch32 c = scan_peek32(s);
    if(ch == '_' || unicode_alpha(c))
        return scan_identifier(s, c);

    // Erro: caractere não reconhecido
    Diagnostic *diag = diag_unrecognized(scan_loc(s), c);
    scan_report(s, diag);
    scan_advance(s); // consome o caractere
    return scan_make_token(s, TOK_erro);
}

StringView scan_get_text(const ScanState *s) {
    return (StringView) { .text = s->start, .length = s->length };
}

// Utilitários privados --------------------------------------------------------

char scan_advance(ScanState *s) {
    char ch = scan_peek(s);
    if(ch == END) return END;
    s->length += unicode_len_utf8(ch);
    s->end_col += 1;
    return ch;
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
            Diagnostic *d = diag_bad_utf8(scan_loc(s), err);
            scan_report(s, d);
        }
        s->length += 1;
    }
    return c;
}

Loc scan_loc(const ScanState *s) {
    int len = s->end_col - s->col;
    return (Loc) { .line = s->line, .col = s->col, .visual_length = len };
}


Token scan_make_token(const ScanState *s, TipoToken tok) {
    return (Token) { .tipo = tok, .loc = scan_loc(s) };
}

void scan_report(ScanState *s, Diagnostic *d) {
    // Emitir um diagnóstico significa simplesmente adicioná-lo à lista
    // de diagnósticos a que o scanner tem acesso
    generic_vec_push(s->diagnostics, d);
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
