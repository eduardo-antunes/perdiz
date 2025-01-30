#include <stdbool.h>

#include "diagnostics/core.h"
#include "strings/view.h"
#include "tokens.h"
#include "scanner.h"
#include "unicode.h"

#include "strings/core.h"
#include "strings/repo.h"
#include "diagnostics/init_utils.h"

// Checa se um caractere finaliza o literal de texto
static bool end_text(char ch) {
    return ch == '"' || ch == '\r' || ch == '\n' || ch == END;
}

// Interpreta uma sequência de escape. Retorna 0 e emite um diagnóstico em
// caso de erro (sequência de escape inválida)
static char interpret_escape(ScanState *s) {
    scan_advance(s); // consome '\'
    char ch = scan_peek(s), val = 0;
    switch(ch) {
        // Flashbacks do clássico discurso do Ken Thompson
        case 'n':  val = '\n'; break;
        case 'r':  val = '\r'; break;
        case 't':  val = '\t'; break;
        case 'v':  val = '\v'; break;
        case '\'': val = '\''; break;
        case '\\': val = '\\'; break;
        case '\"': val = '\"'; break;
    }
    if(val != 0) {
        scan_advance(s); // consome caractere do escape
        return val;
    }
    // Sequência de escape inválida :(
    ch32 esc = scan_peek32(s);
    Loc loc = { .line = s->line, .col = s->end_col - 1, .visual_length = 2 };
    diag_invalid_escape(s->diagnostics, loc, esc);
    return 0;
}

Token scan_char_literal(ScanState *s) {
    scan_advance(s); // consome aspa simples aberta
    s->last_carac = scan_peek32(s);
    if(s->last_carac == '\\')
        s->last_carac = interpret_escape(s);
    else scan_advance(s); // consome o caractere interno

    if(scan_peek(s) != '\'') {
        diag_message(s->diagnostics, scan_loc(s), SEV_error,
                "aspa aberta não foi fechada (literal de caractere inválido)");
    } else scan_advance(s); // consome aspa simples fechada
    return scan_make_token(s, TOK_carac);
}

// -----------------------------------------------------------------------------

// Processa um lexema textual individual. Pela lógica de justaposição, um mesmo
// token de texto pode reunir múltiplos lexemas. Reporta diagnósticos e retorna
// um código diferente de 0 para sinalizar erros
static int text_lexeme(ScanState *s, String *str) {
    char ch;
    scan_advance(s); // consome aspa aberta
    while(!end_text(ch = scan_peek(s))) {
        if(ch == '\\') {
            ch = interpret_escape(s);
            if(ch != 0) {
                // Escape válido
                string_push(str, ch);
                continue;
            }
            // Se o escape for inválido, a contrabarra é desprezada e o
            // caractere imediatamente depois dela é tratado normalmente
            ch = scan_peek(s);
        }
        // Cada codepoint dentro do literal de texto deve ser adicionado,
        // da maneira como foi apresentado, ao valor concreto da string
        int len = unicode_len_utf8(ch);
        string_push_n(str, &s->start[s->length], len);
        scan_advance(s);
    }
    if(ch != '"') {
        diag_message(s->diagnostics, scan_loc(s), SEV_error,
                "aspa aberta não foi fechada (literal de texto inválido)");
        return 1;
    }
    scan_advance(s); // consome aspa fechada
    return 0;
}

// Um token de texto literal é compreendido como uma série de lexemas textuais,
// como definido na função text_lexeme, justapostos, i.e., com seus conteúdos
// devidamente combinados. A lógica da reportagem de sua localização exige
// algumas manobras um tanto quanto peculiares
Token scan_text_literal(ScanState *s) {
    String str;
    string_init(&str);
    Loc loc = scan_loc(s);

    bool first_line = true;
    while(1) {
        int err = text_lexeme(s, &str);
        if(err) {
            // Perde-se toda a string processada até aqui em caso de erro.
            // Eu considero isso aceitável, pois a essa altura o programa já
            // não será compilado de forma alguma
            string_free(&str);
            s->last_texto = string_view_from_parts(NULL, 0);
            return scan_make_token(s, TOK_texto);
        }

        // Se o próximo lexema for um literal de texto, devemos continuar o
        // processo de justaposição de literais. Para chegar ao próximo lexema,
        // usa-se o mesmo método que para chegar ao próximo token
        if(first_line)
            loc.visual_length += scan_loc(s).visual_length;
        size_t len = scan_sync(s);
        if(scan_peek(s) != '"') break;

        // Mágica. Não toque
        if(s->line == loc.line) loc.visual_length += len;
        if(s->line > loc.line) first_line = false;
    }
    // A string resultante desse processo todo é internalizada
    // NOTA a propriedade de memória de str é transferida para o repositório
    // de strings, de modo que não se deve chamar string_free aqui
    s->last_texto = string_repo_get_owned(s->strings, str);
    return (Token) { .tipo = TOK_texto, .loc = loc };
}
