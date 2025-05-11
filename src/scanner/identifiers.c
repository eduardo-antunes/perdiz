#include <ctype.h>
#include <stdbool.h>

#include "scanner.h"
#include "def/tokens.h"
#include "utils/unicode.h"
#include "string/repo.h"

// Checa se o codepoint pode fazer parte de um identificador
static inline bool is_ident(ch32 c) {
    return c == '_' || isdigit(c) ||unicode_alpha(c);
}

// Retorna o próximo codepoint de uma string, usando um contador externo
static ch32 next(const char *text, int *i) {
    ch32 c;
    // O caso de erro é ignorado aqui pois essa função é chamada apenas com
    // strings estaticamente definidas no compilador, e todas elas estão
    // corretamente codificadas
    unicode_get(&text[*i], &c);
    *i += unicode_len_utf8(text[*i]);
    return c;
}

// Retorna se o caractere atual for igual a ch, consumindo-o caso seja
static bool match(ScanState *s, char ch) {
    char current = scan_peek(s);
    if(current == ch) {
        scan_advance(s);
        return true;
    }
    return false;
}

// Processa um token identificador verdadeiro (variável ou constante)
static Token ident(ScanState *s, bool is_upper) {
    while(scan_peek(s) != END) {
        ch32 c = scan_peek32(s);
        if(!is_ident(c)) break;
        if(unicode_lower(c)) is_upper = false;
        scan_advance(s);
    }
    // O identificador processado é internalizado aqui
    Token tok = scan_make_token(s, is_upper ? TOK_const : TOK_ident);
    tok.as.texto = string_repo_get(s->strings, scan_get_text(s));
    return tok;
}

// Processa um token identificador verdadeiro de variável
static inline Token lower_ident(ScanState *s) {
    return ident(s, false); // letras minúsculas foram encontradas
}

// Checa se o identificador à frente corresponde a uma palavra reservada
static Token reserved(ScanState *s, const char *res, TipoToken tok) {
    int i = 0;
    bool is_reserved = true;
    while(scan_peek(s) != END) {
        ch32 current = scan_peek32(s);
        if(!is_ident(current)) break;
        ch32 rc = next(res, &i);
        if(current != rc) {
            is_reserved = false;
            break;
        }
        scan_advance(s);
    }
    if(res[i] != END) is_reserved = false;
    return is_reserved ? scan_make_token(s, tok) : lower_ident(s);
}

// Checa se o identificador à frente é um valor lógico
static Token logic_value(ScanState *s, bool val) {
    // Para 'verdadeiro', considera que 'v' já foi consumido e testado
    // Para 'falso', considera que 'fa' já foi consumido e testado
    Token tok = val ? reserved(s, "erdadeiro", TOK_logico)
        : reserved(s, "lso", TOK_logico);
    if(tok.tipo != TOK_logico) return tok;
    tok.as.logico = val;
    return tok;
}

// Processa identificadores que começam com 'c', que podem ser as palavras
// reservadas 'cada' ou 'caso'
static Token starts_with_c(ScanState *s) {
    if(!match(s, 'a')) return reserved(s, "hega", TOK_chega);
    switch(scan_peek(s)) {
        case 'd':
            scan_advance(s);
            return reserved(s, "a", TOK_cada );
        case 's':
            scan_advance(s);
            return reserved(s, "o", TOK_caso );
        case 'r':
            scan_advance(s);
            return reserved(s, "actere", TOK_tipo_carac);
    }
    return lower_ident(s);
}

// Processa identificadores que começam com 'e', que podem ser as palavras
// reservadas 'e', 'enquanto', 'escolha' ou 'estrutura'
static Token starts_with_e(ScanState *s) {
    if(!is_ident(scan_peek32(s)))
        return scan_make_token(s, TOK_conj); // acabaram as letras
    switch(scan_peek(s)) {
        case 's':
            // Mais possibilidades...
            scan_advance(s);
            break;
        case 'n':
            scan_advance(s);
            return reserved(s, "quanto", TOK_enquanto );
        default: return lower_ident(s);
    }
    switch(scan_peek(s)) {
        case 'c':
            scan_advance(s);
            return reserved(s, "olha"  , TOK_escolha   );
        case 't':
            scan_advance(s);
            return reserved(s, "rutura", TOK_estrutura );
    }
    return lower_ident(s);
}

// Processa identificadores que começam com 'f', que podem ser as palavras
// reservadas 'falso' (valor lógico 0) ou 'função'
static Token starts_with_f(ScanState *s) {
    switch(scan_peek(s)) {
        case 'a':
            scan_advance(s);
            return logic_value(s, false);
        case 'u':
            scan_advance(s);
            return reserved(s, "nção", TOK_funcao);
    }
    return lower_ident(s);
}

// Processa identificadores que começam com 'p', que podem ser as palavras
// reservadas 'padrão', 'para', 'passo' e próximo
static Token starts_with_p(ScanState *s) {
    if(!match(s, 'a')) return reserved(s, "róximo", TOK_proximo);
    switch(scan_peek(s)) {
        case 'd':
            scan_advance(s);
            return reserved(s, "rão", TOK_padrao );
        case 'r':
            scan_advance(s);
            return reserved(s, "a"  , TOK_para   );
        case 's':
            scan_advance(s);
            return reserved(s, "so" , TOK_passo  );
    }
    return lower_ident(s);
}

// Processa identificadores que começam com 'r', que podem ser palavras
// reservadas 'real' ou 'retorne'
static Token starts_with_r(ScanState *s) {
    if(!match(s, 'e')) return lower_ident(s);
    switch(scan_peek(s)) {
        case 'a':
            scan_advance(s);
            return reserved(s, "l", TOK_tipo_real);
        case 't':
            scan_advance(s);
            return reserved(s, "orne", TOK_retorne);
    }
    return lower_ident(s);
}

// Processa identificadores que começam com 's', que podem ser palavras
// reservadas 'se', 'seja' ou 'senão'
static Token starts_with_s(ScanState *s) {
    // Não pode ser 'se', 'seja' nem 'senão'
    if(!match(s, 'e')) return lower_ident(s);
    if(!is_ident(scan_peek32(s)))
        return scan_make_token(s, TOK_se); // acabaram as letras
    switch(scan_peek(s)) {
        case 'j':
            scan_advance(s);
            return reserved(s, "a" , TOK_seja  );
        case 'n':
            scan_advance(s);
            return reserved(s, "ão", TOK_senao );
    }
    return lower_ident(s);
}

// Processa identificadores que começam com '_'
static Token starts_with_underscore(ScanState *s) {
    // Underlines são um caso especial, pois identificadores que consistam
    // apenas deles devem ser tratados como variáveis e não como constantes
    while(scan_peek(s) == '_') scan_advance(s);
    ch32 c = scan_peek32(s);
    if(!is_ident(c)) return scan_make_token(s, TOK_ident);
    return ident(s, unicode_upper(c));
}

// Processa tokens identificadores
Token scan_identifier(ScanState *s, ch32 start) {
    Token tok;
    scan_advance(s);
    // Para o reconhecimento de palavras reservadas, a estratégia utilizada é
    // a de trie. É a estratégia mais manual, mas que oferece melhor desempenho
    switch(start) {
        // Casos simples: caracteres que só podem começar 1 palavra reservada
        case 'a': tok = reserved(s, "té"    , TOK_ate          ); break;
        case 'd': tok = reserved(s, "e"     , TOK_de           ); break;
        case 'i': tok = reserved(s, "nteiro", TOK_tipo_inteiro ); break;
        case 'l': tok = reserved(s, "ógico" , TOK_tipo_logico  ); break;
        case 'n': tok = reserved(s, "ão"    , TOK_neg          ); break;
        case 'o': tok = reserved(s, "u"     , TOK_disj         ); break;
        case 't': tok = reserved(s, "exto"  , TOK_tipo_texto   ); break;
        case 'v': tok = logic_value(s, true); break;

        // Casos mais complexos são delegados a funções separadas
        case 'c': tok = starts_with_c(s); break;
        case 'e': tok = starts_with_e(s); break;
        case 'f': tok = starts_with_f(s); break;
        case 'p': tok = starts_with_p(s); break;
        case 'r': tok = starts_with_r(s); break;
        case 's': tok = starts_with_s(s); break;
        case '_': tok = starts_with_underscore(s); break;

        // Aqui não há nenhuma possibilidade de que o identificador seja uma
        // palavra reservada. Trata-se portante de um identificador comum
        default: tok = ident(s, unicode_upper(start)); break;
    }
    return tok;
}
