#include "str.h"
#include <cctype>
#include <sstream>
#include <string_view>
using std::string_view;

#include "tipos.h"
#include "tokens.h"
#include "scanner.h"
#include <utf8proc.h>

#include "diagnostics/scanner.h"
using namespace scan_diag;

#define END '\0'

// Checa se o codepoint é alfabético
static bool isalpha32(ch32 c) {
    return utf8proc_category_string(c)[0] == 'L';
}

// Analisa o código a partir da última posição e gera um único token,
// avançando o scanner no processo. É a função principal do Scanner
Token Scanner::get_token() {
    skip_useless();
    start_ = &start_[length_];
    col_ = end_col_;
    length_ = 0;

    Token_t tipo;
    bool ok = true;
    ch32 c = peek32();
    switch(c) {
        case '(': advance(); tipo = TOK_OPEN_PAREN; break;
        case ')': advance(); tipo = TOK_CLOSE_PAREN; break;
        case '{': advance(); tipo = TOK_OPEN_CURLY; break;
        case '}': advance(); tipo = TOK_CLOSE_CURLY; break;
        case ';': advance(); tipo = TOK_SEMI; break;
        case '+': advance(); tipo = TOK_PLUS; break;
        case '-': advance(); tipo = TOK_MINUS; break;
        case '*': advance(); tipo = TOK_STAR; break;
        case '%': advance(); tipo = TOK_PERCENT; break;
        case '_': tipo = word_token(c); break;
        case '"': return text_token();

        case '/': tipo = accept2(TOK_SLASH,   '/', TOK_DSLASH); break;
        case '<': tipo = accept2(TOK_LESS,    '=', TOK_LESS_EQ); break;
        case '>': tipo = accept2(TOK_GREATER, '=', TOK_GREATER_EQ); break;
        case '=': tipo = accept2(TOK_EQUAL,   '=', TOK_EQUAL_EQ); break;
        case '!': tipo = accept2(TOK_ERROR,   '=', TOK_BANG_EQ); break;
        case END: tipo = TOK_END; break;
        default: ok = false;
    }
    if(ok) return make_token(tipo);

    if(isdigit(c)) {
        tipo = number_token();
        return make_token(tipo);
    }
    if(isalpha32(c)) {
        tipo = word_token(c);
        return make_token(tipo);
    }

    advance();
    report<unrecognized>(loc(), peek_text());
    return make_token(TOK_ERROR);
}

// Fornece o primeiro codepoint da string dada, a não ser que um erro de
// codificação ocorra. Se for esse o caso, retorna o código de erro do utf8proc;
// do contrário, retorna zero
static utf8proc_ssize_t get_ch32(const char *text, ch32 *c) {
    auto err = utf8proc_iterate((utf8proc_uint8_t*) text, -1, c);
    if(err < 0) return err;
    return 0;
}

// Retorna o tamanho do codepoint que se inicia com ch, em bytes
static inline utf8proc_int8_t len_utf8(char ch) {
    return utf8proc_utf8class[(utf8proc_uint8_t)ch];
}

// Retorna o codepoint válido atual
inline ch32 Scanner::peek32() {
    ch32 c = END;
    bool first = true;
    utf8proc_ssize_t err;
    while(peek() != END) {
        // Caso haja um trecho do código-fonte incorretamente codificado,
        // esse trecho é ignorado e um erro de codificação é produzido. Esse
        // erro, até onde sei, é muito raro
        err = get_ch32(&start_[length_], &c);
        if(err >= 0) break;
        if(first) {
            first = false;
            report<bad_utf8>(loc(), err);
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
    length_ += len_utf8(start_[length_]);
    end_col_ += 1;
    return ch;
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

// Processa um token numérico, inteiro ou real
Token_t Scanner::number_token() {
    int num = 0;
    bool ok = true;
    while(ok && peek() != END) {
        char ch = peek();
        switch(ch) {
            case '.':
                advance();
                real_ = static_cast<double>(num) + decimal_part();
                return TOK_REAL;
            case '_':
                // Underlines são permitidos e ignorados aqui
                break;
            default:
                if(isdigit(ch)) num = num * 10 + (ch - '0');
                else ok = false;
        }
        if(ok) advance();
    }
    integral_ = num;
    return TOK_INTEIRO;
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

// Processa um token de texto literal (string)
Token Scanner::text_token() {
    Loc prev_loc;
    std::ostringstream texto;
    do {
        bool esc;
        advance(); // consome '"'
        int prev_length = length_;
        while(peek() != '"') {
            char ch = peek();
            if(ch == END || ch == '\n') {
                report<bad_text>(loc());
                texto_ = NO_STR; // literal inválido
                return make_token(TOK_TEXTO);
            }
            if(ch == '\\') {
                ch = escape(esc);
                if(esc) texto << ch;
            } else {
                advance();
                // A função advance avança de codepoint em codepoint, mas a string
                // deve ser construída byte a byte incluindo todos os bytes. Para
                // obter esse efeito, esse for itera sobre cada byte
                for(int i = prev_length; i < length_; ++i)
                    texto << start_[i];
            }
            prev_length = length_;
        }
        advance(); // consome '"'

        // Na lógica de justaposição de strings, literais válidos que estejam
        // separados apenas por espaço em branco ou comentários devem ser
        // tratados como uma única string
        prev_loc = loc();
        skip_useless();
    } while(peek() == '\"');

    texto_ = strings_.get(texto.view());
    return { TOK_TEXTO, prev_loc };
}

// Interpreta uma sequência de escape em uma string
char Scanner::escape(bool &esc) {
    // No momento, todas as sequências suportadas são muito simples, e é bem
    // possível que continuem dessa forma, a fim de manter a simplicidade da
    // linguagem. Quando uma sequência não reconhecida é fornecida, o '\' é
    // simplesmente ignorado e um aviso é emitido
    char ch = 0;
    esc = true;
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
        default: esc = false;
    }
    if(esc) advance(); // consome o caractere remanescente da sequência
    else {
        Loc loc = { line_, start_col, end_col_ - start_col + 1 };
        string_view e = string_view(start, start + len_utf8(peek()) + 1);
        report<fake_escape_sequence>(loc, e);
    }
    return ch;
}

// Checa se o codepoint pode fazer parte de um identificador
static inline bool is_ident(ch32 c) {
    return c == '_' || isdigit(c) || isalpha32(c);
}

// Processa tokens identificadores (regulares e constantes), bem como palavras
// reservadas (que apresentam a mesma estrutura léxica)
Token_t Scanner::word_token(ch32 start_c) {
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
        case 'n': return check_res("ão", TOK_NEG);
        case 'o': return check_res("u", TOK_DISJ);
        case 'f': integral_ = 0; return check_res("also", TOK_LOGICO);
        case 'v': integral_ = 1; return check_res("erdadeiro", TOK_LOGICO);

        // 2 possibilidades: para, padrão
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
            }
            break;

        // 3 possibilidades: se, seja, senão
        case 's':
            if(peek() != 'e')
                return identifier_token(false);
            advance();
            start_c = peek32();
            if(!is_ident(start_c))
                return TOK_SE;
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
                    if(!is_ident(peek32())) return TOK_CONJ;
                    return identifier_token(false);
            }
            break;

        // Underlines são um caso especial, pois identificadores que consistam
        // apenas deles devem ser tratados como variáveis e não como constantes
        case '_':
            while(peek() == '_') advance();
            start_c = peek32();
            if(!is_ident(start_c)) return TOK_IDENT;
            return identifier_token(utf8proc_isupper(start_c));
    }
    // Nenhuma palavra reservada é possível; temos um identificador comum
    return identifier_token(utf8proc_isupper(start_c));
}

// Retorna o próximo codepoint de uma string, usando um contador externo
static ch32 next_ch32(const char *text, int &i) {
    ch32 c;
    // O caso de erro é ignorado aqui pois essa função é chamada apenas com
    // strings estaticamente definidas no compilador, e todas elas estão
    // corretamente codificadas
    get_ch32(&text[i], &c);
    i += len_utf8(text[i]);
    return c;
}

// Checa se o identificador à frente corresponde a uma palavra reservada específica
Token_t Scanner::check_res(const char *res, Token_t tok) {
    int i = 0;
    bool reserved = true;
    while(peek() != END) {
        ch32 current = peek32();
        if(!is_ident(current)) break;
        ch32 rc = next_ch32(res, i);
        if(current != rc) {
            reserved = false;
            break;
        }
        advance();
    }
    if(res[i] != END) reserved = false;
    return reserved ? tok : identifier_token(false);
}

// Processa um token identificador (regular ou constante) incondicionalmente
Token_t Scanner::identifier_token(bool upper) {
    while(peek() != END) {
        ch32 c = peek32();
        if(!is_ident(c)) break;
        if(utf8proc_islower(c)) upper = false;
        advance();
    }
    return upper ? TOK_CONST : TOK_IDENT;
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
