#ifndef RASCUNHO_SCANNER_H
#define RASCUNHO_SCANNER_H

#include <utf8proc.h>
#include <string_view>
#include <memory>

#include "str.h"
#include "tokens.h"
#include "errors.h"

// Caractere de 32 bits, armazena um codepoint de Unicode. Um único codepoint
// basta para representar qualquer letra na língua portuguesa
using ch32 = utf8proc_int32_t;

// Analisador léxico
class Scanner {
public:
    Scanner(const char *source_code, String_repo &strings)
        : strings_(strings), start_(source_code), length_(0)
        , col_(1), end_col_(1), line_(1), real_(0), integral_(0) {}

    // Analisa o código a partir da última posição e gera um único token,
    // avançando o scanner no processo. É a função principal do Scanner
    Token get_token();

    // Retorna texto do último token como um string view. NOTA isso significa
    // que o valor de retorno só será válido enquanto o código-fonte estiver na
    // memória!
    std::string_view peek_text() const {
        return std::string_view(start_, length_);
    };

    // Retorna a localização do último token
    Loc loc() const { return { line_, col_, end_col_ }; }

    // Métodos que fornecem o valor concreto para o último token literal
    // reconhecido, a depender de seu tipo
    int last_int() const     { return integral_; }
    bool last_bool() const   { return integral_ != 0; }
    double last_real() const { return real_; }
    Str last_texto() const   { return texto_; }

    // Fornece o último erro identificado ou null, caso todos os erros já tenham
    // sido retornados anteriormente
    std::unique_ptr<Error> last_error();

private:
    String_repo &strings_;  // repositório de strings literais
    const char *start_;     // referência ao caractere atual no código
    int length_;            // tamanho do texto do último token, em bytes
    int col_, end_col_;     // colunas de início e final do último token
    int line_;              // linha do último token

    double real_;  // valor do último literal real
    int integral_; // valor do último literal inteiro/lógico
    Str texto_;    // identificador do último texto internalizado

    // Conjunto de erros identificados até agora
    std::vector<std::unique_ptr<Error>> errors_;

    char peek() const { return start_[length_]; } // retorna caractere atual

    ch32 peek32();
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
