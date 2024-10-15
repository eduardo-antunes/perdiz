#ifndef RASCUNHO_SCANNER_H
#define RASCUNHO_SCANNER_H

#include <cstdint>
#include <utf8proc.h>
#include <string_view>

#include "str.h"
#include "tokens.h"

struct Loc { int line, col; };

// 32 bits são usados para representar code points de Unicode. Para a língua
// portuguesa, eles fornecem uma abstração quase 100% adequada para caracteres.
// O tipo ch32 é fornecido pela utf8proc e armazena um codepoint
using ch32 = utf8proc_int32_t;

// Analisador léxico
class Scanner {
public:
    Scanner(const char *source_code, String_repo &repo)
        : repo_(repo), start_(source_code), length_(0), col_(1), end_col_(1)
        , line_(1), real_(0), integral_(0) {}

    // Analisa o código a partir da última posição e gera um único token,
    // avançando o scanner no processo
    Token get_token();

    // Retorna texto do último token como um string view
    std::string_view peek_text() const {
        return std::string_view(start_, length_);
    };

    // Retorna localização do último token
    Loc loc() { return { line_, col_ }; }

    // Valores concretos para tokens literais
    int last_int() const { return integral_; }
    bool last_bool() const { return integral_ != 0; }
    double last_real() const { return real_; }
    Str last_texto() const { return texto_; }

    // Analisa todo o código restante a partir da última posição, imprimindo
    // os tokens gerados de forma legível
    void tokenize_debug();

private:
    String_repo &repo_;  // repositório de strings literais
    const char *start_; // referência ao caractere atual no código
    int length_;        // tamanho do texto do último token, em bytes
    int col_, end_col_; // colunas de início e final do último token
    int line_;          // linha do último token

    // Valores concretos dos últimos literais reconhecidos
    double real_;
    uint32_t integral_;
    Str texto_;

    char peek() const { return start_[length_]; } // retorna caractere atual

    ch32 peek32() const;
    char advance();
    Token accept2(Token a, char ch, Token b);

    Token number_token();
    double decimal_part();
    Token str_token();
    char interpret_escape(bool &esc);

    Token word_token(ch32 start_c);
    Token check_res(const char *res, Token tok);
    Token identifier_token(bool upper);

    void skip_useless();
};

#endif // RASCUNHO_SCANNER_H
