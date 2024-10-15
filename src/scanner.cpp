#include <sstream>
#include <utf8proc.h>
#include <fmt/format.h>
#include <cctype>

#include "tipos.h"
#include "tokens.h"
#include "scanner.h"

using fmt::print;
#define END '\0'

// Checa se o codepoint é alfabético
static bool isalpha32(ch32 c) {
    return utf8proc_category_string(c)[0] == 'L';
}

// Analisa o código a partir da última posição e gera um único token,
// avançando o scanner no processo
Token Scanner::get_token() {
    skip_useless();
    start_ = &start_[length_];
    col_ = end_col_;
    length_ = 0;

    ch32 c = peek32();
    switch(c) {
        case '(': advance(); return TOK_OPEN_PAREN;
        case ')': advance(); return TOK_CLOSE_PAREN;
        case '{': advance(); return TOK_OPEN_CURLY;
        case '}': advance(); return TOK_CLOSE_CURLY;
        case ';': advance(); return TOK_SEMI;
        case '+': advance(); return TOK_PLUS;
        case '-': advance(); return TOK_MINUS;
        case '*': advance(); return TOK_STAR;
        case '%': advance(); return TOK_PERCENT;
        case '"': return str_token();

        case '/': return accept2(TOK_SLASH,   '/', TOK_DSLASH);
        case '<': return accept2(TOK_LESS,    '=', TOK_LESS_EQ);
        case '>': return accept2(TOK_GREATER, '=', TOK_GREATER_EQ);
        case '=': return accept2(TOK_EQUAL,   '=', TOK_EQUAL_EQ);
        case '!': return accept2(TOK_ERR,   '=', TOK_BANG_EQ);
        case END: return TOK_END;
    }
    if(isdigit(c)) return number_token();
    if(c == '_' || isalpha32(c))
        return word_token(c);

    advance();
    return TOK_ERR;
}

// Analisa todo o código restante a partir da última posição, imprimindo
// os tokens gerados de forma legível
void Scanner::tokenize_debug() {
    const char blanks[] = "                      ";
    while(peek() != END) {
        Token token = get_token();
        if(token == TOK_END) break;
        print("{:02d}:{:02d} '{}'", line_, col_, peek_text());
        // A ideia é exibir as informações de cada token em colunas. Porém, o
        // texto original (a segunda coluna) tem um tamanho variável. Por isso,
        // deve-se inserir uma quantidade n variável de espaços em branco após
        // o texto para manter um estilo de colunas
        int n = (int) sizeof(blanks) - (end_col_ - col_);
        if(n > 0) print("{:.{}s}", blanks, n);
        else print(" ");

        print("{}", token_text[token]);
        switch(token) {
            case TOK_INTEIRO: print("({})", integral_); break;
            case TOK_LOGICO: print("({})", integral_); break;
            case TOK_REAL: print("({:g})", real_); break;
            default: break;
        }
        print("\n");
    }
}

// Retorna o primeiro codepoint da string utf-8 dada
static ch32 get_ch32(const char *text) {
    utf8proc_ssize_t err; ch32 c;
    if((err = utf8proc_iterate((utf8proc_uint8_t*)text, -1, &c)) < 0) {
        // Erro de codificação utf-8, raro na prática eu espero
        print(stderr, "{}\n", utf8proc_errmsg(err));
        exit(1);
    }
    return c;
}

// Retorna o tamanho do codepoint que se inicia com ch, em bytes
static inline auto len_utf8(char ch) {
    return utf8proc_utf8class[(utf8proc_uint8_t) ch];
}

// Retorna o codepoint atual
inline ch32 Scanner::peek32() const {
    return get_ch32(&start_[length_]);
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
Token Scanner::accept2(Token a, char ch, Token b) {
    advance();
    if(peek() == ch) {
        advance();
        return b;
    }
    return a;
}

// Processa um token numérico, inteiro ou real
Token Scanner::number_token() {
    bool ok = true;
    uint32_t num = 0;
    while(ok && peek() != END) {
        char ch = peek();
        switch(ch) {
            case '.':
                advance();
                real_ = (double) num + decimal_part();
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
Token Scanner::str_token() {
    bool esc;
    std::ostringstream texto;
    advance(); // consome "
    int prev_length = length_;
    while(peek() != '"') {
        char ch = peek();
        if(ch == END || ch == '\n')
            return TOK_ERR_TEXTO_ABERTO;
        advance();
        if(ch == '\\') {
            ch = interpret_escape(esc);
            if(esc) texto << ch;
        } else
            // A função advance avança de codepoint em codepoint, mas a string
            // deve ser construída byte a byte incluindo todos os bytes. Para
            // obter esse efeito, esse for itera sobre cada byte
            for(int i = prev_length; i < length_; ++i)
                texto << start_[i];
        prev_length = length_;
    }
    texto_ = repo_.get(texto.view());
    advance(); // consome "
    return TOK_TEXTO;
}

// Interpreta uma sequência de escape em uma string
char Scanner::interpret_escape(bool &esc) {
    // No momento, todas as sequências suportadas são muito simples, e é bem
    // possível que continuem dessa forma, a fim de manter a simplicidade da
    // linguagem. Quando uma sequência não reconhecida é fornecida, o '\' é
    // simplesmente ignorado
    char ch = 0;
    esc = true;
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
    return ch;
}

// Checa se o codepoint pode fazer parte de um identificador
static inline bool is_ident(ch32 c) {
    return c == '_' || isdigit(c) || isalpha32(c);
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
        case 'p': return check_res("adrão", TOK_PADRAO);
        case 'f': integral_ = 0; return check_res("also", TOK_LOGICO);
        case 'v': integral_ = 1; return check_res("erdadeiro", TOK_LOGICO);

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
    ch32 c = get_ch32(&text[i]);
    i += len_utf8(text[i]);
    return c;
}

// Checa se o identificador à frente corresponde a uma palavra reservada específica
Token Scanner::check_res(const char *res, Token tok) {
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
Token Scanner::identifier_token(bool upper) {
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
