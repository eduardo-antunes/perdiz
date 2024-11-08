#include "tipos.h"
#include "tokens.h"
#include "scanner.h"
#include "utf8-utils.h"
#include <cctype>

// Checa se o codepoint pode fazer parte de um identificador
static inline bool isident(ch32 c) {
    return c == '_' || isdigit(c) || utf8::alpha(c);
}

// Processa tokens identificadores (regulares e constantes), bem como palavras
// reservadas (que apresentam a mesma estrutura léxica)
Token Scanner::word_token(ch32 start_c) {
    advance();
    switch(start_c) {
        // Palavras-chave de tipos nativos. Esse é um esquema temporário;
        // posteriormente tipos seriam representados por identificadores comuns,
        // definidos em uma tabela específica
        case 'i':
            integral_ = TIPO_INTEIRO;
            return check_res("nteiro", TOK_TIPO);
        case 'r':
            integral_ = TIPO_REAL;
            return check_res("eal", TOK_TIPO);
        case 'l':
            integral_ = TIPO_LOGICO;
            return check_res("ógico", TOK_TIPO);
        case 'c':
            if(peek() != 'a')
                return identifier_token(false);
            advance();
            switch(peek()) {
                case 'd':
                    advance();
                    return check_res("a", TOK_CADA);
                case 'r':
                    advance();
                    integral_ = TIPO_CARACTERE;
                    return check_res("actere", TOK_TIPO);
                case 's':
                    advance();
                    return check_res("o", TOK_CASO);
            }
        case 't':
            integral_ = TIPO_TEXTO;
            return check_res("exto", TOK_TIPO);

        // 1 possibilidade de palavra reservada apenas
        case 'a': return check_res("té", TOK_ATE);
        case 'd': return check_res("e", TOK_DE);
        case 'n': return check_res("ão", TOK_NEG);
        case 'o': return check_res("u", TOK_DISJ);
        case 'f': integral_ = 0; return check_res("also", TOK_LOGICO);
        case 'v': integral_ = 1; return check_res("erdadeiro", TOK_LOGICO);

        // 3 possibilidades: para, passo, padrão
        case 'p':
            if(peek() != 'a')
                return identifier_token(false);
            advance();
            start_c = peek32();
            switch(start_c) {
                case 'd':
                    advance();
                    return check_res("rão", TOK_PADRAO);
                case 'r':
                    advance();
                    return check_res("a", TOK_PARA);
                case 's':
                    advance();
                    return check_res("so", TOK_PASSO);
            }
            break;

        // 3 possibilidades: se, seja, senão
        case 's':
            if(peek() != 'e')
                return identifier_token(false);
            advance();
            start_c = peek32();
            if(!isident(start_c))
                return make_token(TOK_SE);
            advance();
            switch(start_c) {
                case 'j': return check_res("a", TOK_SEJA);
                case 'n': return check_res("ão", TOK_SENAO);
            }
            break;

        // 4 possibilidades: e, enquanto, escolha, estrutura
        case 'e':
            switch(peek()) {
                case 'n':
                    advance();
                    return check_res("quanto", TOK_ENQUANTO);
                case 's':
                    advance();
                    start_c = advance();
                    switch(start_c) {
                        case 'c': return check_res("olha", TOK_ESCOLHA);
                        case 't': return check_res("rutura", TOK_ESTRUTURA);
                        default: return identifier_token(false);
                    }
                default:
                    if(!isident(peek32())) return make_token(TOK_CONJ);
                    return identifier_token(false);
            }
            break;

        // Underlines são um caso especial, pois identificadores que consistam
        // apenas deles devem ser tratados como variáveis e não como constantes
        case '_':
            while(peek() == '_') advance();
            start_c = peek32();
            if(!isident(start_c)) return make_token(TOK_IDENT);
            return identifier_token(utf8::upper(start_c));
    }
    // Nenhuma palavra reservada é possível; temos um identificador comum
    return identifier_token(utf8::upper(start_c));
}

// Retorna o próximo codepoint de uma string, usando um contador externo
static ch32 next_ch32(const char *text, int &i) {
    ch32 c;
    // O caso de erro é ignorado aqui pois essa função é chamada apenas com
    // strings estaticamente definidas no compilador, e todas elas estão
    // corretamente codificadas
    utf8::get_ch32(&text[i], &c);
    i += utf8::len(text[i]);
    return c;
}

// Checa se o identificador à frente corresponde a uma palavra reservada específica
Token Scanner::check_res(const char *res, Token_t tok) {
    int i = 0;
    bool reserved = true;
    while(peek() != END) {
        ch32 current = peek32();
        if(!isident(current)) break;
        ch32 rc = next_ch32(res, i);
        if(current != rc) {
            reserved = false;
            break;
        }
        advance();
    }
    if(res[i] != END) reserved = false;
    return reserved ? make_token(tok) : identifier_token(false);
}

// Processa um token identificador (regular ou constante) incondicionalmente
Token Scanner::identifier_token(bool upper) {
    while(peek() != END) {
        ch32 c = peek32();
        if(!isident(c)) break;
        if(utf8::lower(c)) upper = false;
        advance();
    }
    Token_t tok = upper ? TOK_CONST : TOK_IDENT;
    return make_token(tok);
}
