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

// -----------------------------------------------------------------------------

// Retorna se o caractere atual for igual a ch, consumindo-o caso seja
static bool match(ScanState *s, char ch) {
    if(scan_peek(s) == ch) {
        scan_advance(s);
        return true;
    }
    return false;
}

// Aplica is_ident no codepoint atual
static inline bool peek_ident(ScanState *s) {
    return is_ident(scan_peek(s));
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
    s->val.texto = string_repo_get(s->strings, scan_text(s));
    return scan_mktok(s, is_upper ? TOK_const : TOK_ident);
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
    return is_reserved ? scan_mktok(s, tok) : lower_ident(s);
}

// Checa se o identificador à frente é um valor lógico
static Token logic_value(ScanState *s, bool val) {
    // Para 'verdadeiro', considera que 'v' já foi consumido e testado
    // Para 'falso', considera que 'fa' já foi consumido e testado
    s->val.logico = val;
    return val ? reserved(s, "erdadeiro", TOK_logico)
        : reserved(s, "lso", TOK_logico);
}

// -----------------------------------------------------------------------------

// Processa identificadores que começam com c
static Token starts_with_c(ScanState *s) {
    switch(scan_peek(s)) {
    case 'a': scan_advance(s); /* mais possibilidades */ break;
    case 'o': scan_advance(s); return reserved(s, "ntinue", TOK_continue);
    default: return lower_ident(s);
    }
    switch(scan_peek(s)) {
    case 'd': scan_advance(s); return reserved(s, "a", TOK_cada );
    case 's': scan_advance(s); return reserved(s, "o", TOK_caso );
    case 'r': scan_advance(s); return reserved(s, "actere", TOK_tipo_carac);
    }
    return lower_ident(s);
}

// Processa identificadores que começam com e
static Token starts_with_e(ScanState *s) {
    if(!peek_ident(s)) return scan_mktok(s, TOK_conj);
    switch(scan_peek(s)) {
    case 's': scan_advance(s); /* mais possibilidades */ break;
    case 'n': scan_advance(s); return reserved(s, "quanto", TOK_enquanto );
    case 'x': scan_advance(s); return reserved(s, "terna", TOK_externa);
    default: return lower_ident(s);
    }
    switch(scan_peek(s)) {
    case 'c': scan_advance(s); return reserved(s, "olha", TOK_escolha);
    case 't': scan_advance(s); return reserved(s, "rutura", TOK_estrutura );
    }
    return lower_ident(s);
}

// Processa identificadores que começam com f
static Token starts_with_f(ScanState *s) {
    switch(scan_peek(s)) {
    case 'a': scan_advance(s); return logic_value(s, false);
    case 'u': scan_advance(s); return reserved(s, "nção", TOK_funcao);
    }
    return lower_ident(s);
}

// Processa identificadores que começam com p
static Token starts_with_p(ScanState *s) {
    if(!match(s, 'a')) return lower_ident(s);
    switch(scan_peek(s)) {
    case 'r': scan_advance(s); /* mais possibilidades */ break;
    case 'd': scan_advance(s); return reserved(s, "rão", TOK_padrao);
    case 's': scan_advance(s); return reserved(s, "so", TOK_passo);
    default: return lower_ident(s);
    }
    switch(scan_peek(s)) {
    case 'a': scan_advance(s); return scan_mktok(s, TOK_para);
    case 'e': scan_advance(s); return scan_mktok(s, TOK_pare);
    }
    return lower_ident(s);
}

// Processa identificadores que começam com r
static Token starts_with_r(ScanState *s) {
    if(!match(s, 'e')) return lower_ident(s);
    switch(scan_peek(s)) {
    case 'a': scan_advance(s); return reserved(s, "l", TOK_tipo_real);
    case 't': scan_advance(s); return reserved(s, "orne", TOK_retorne);
    case 'v': scan_advance(s); return reserved(s, "erso", TOK_reverso);
    }
    return lower_ident(s);
}

// Processa identificadores que começam com s
static Token starts_with_s(ScanState *s) {
    if(!match(s, 'e')) return lower_ident(s);
    if(!peek_ident(s)) return scan_mktok(s, TOK_se);
    switch(scan_peek(s)) {
    case 'j': scan_advance(s); return reserved(s, "a", TOK_seja);
    case 'n': scan_advance(s); return reserved(s, "ão", TOK_senao);
    }
    return lower_ident(s);
}

// Processa identificadores que começam com _
static Token starts_with_underline(ScanState *s) {
    // Underlines são um caso especial, pois identificadores que consistam
    // apenas deles devem ser tratados como variáveis e não como constantes
    while(scan_peek(s) == '_') scan_advance(s);
    ch32 c = scan_peek32(s);
    if(!is_ident(c)) return scan_mktok(s, TOK_ident);
    return ident(s, unicode_upper(c));
}

// -----------------------------------------------------------------------------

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
    case '_': tok = starts_with_underline(s); break;

    // Aqui não há nenhuma possibilidade de que o identificador seja uma
    // palavra reservada. Trata-se portante de um identificador comum
    default: tok = ident(s, unicode_upper(start)); break;
    }
    return tok;
}
