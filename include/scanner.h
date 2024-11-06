#ifndef RASCUNHO_SCANNER_H
#define RASCUNHO_SCANNER_H

#include "str.h"
#include "tokens.h"
#include "utf8-utils.h"
#include "diagnostics/core.h"
#include <string_view>

#define END '\0'

// Analisador léxico
class Scanner : public Doctor {
public:
    Scanner(const char *source_code, String_repo &strings, Diagnostics &diags)
        : Doctor(diags), strings_(strings), start_(source_code) {}

    // Analisa o código a partir da última posição e gera um único token,
    // avançando o scanner no processo. É a função principal do Scanner
    Token get_token();

    // Retorna texto do último token como um string view
    std::string_view peek_text() const {
        return std::string_view(start_, length_);
    };

    // Métodos que fornecem o valor concreto para o último token literal
    // reconhecido, a depender de seu tipo
    int    last_int()   const { return integral_; }
    bool   last_bool()  const { return integral_ != 0; }
    double last_real()  const { return real_; }
    Str    last_texto() const { return texto_; }

private:
    String_repo &strings_; // repositório de strings literais

    const char *start_; // referência ao caractere atual no código
    int length_ = 0;    // tamanho do texto do último token, em bytes
    int col_ = 1;       // coluna de início do último token
    int end_col_ = 1;   // coluna de final do último token
    int line_ = 1;      // linha do último token

    double real_ = 0;  // valor do último literal real
    int integral_ = 0; // valor do último literal inteiro/lógico
    Str texto_;        // identificador do último texto internalizado

    // Retorna o caractere atual no código
    char peek() const { return start_[length_]; }

    // Retorna a localização atual
    inline Loc current_loc() const {
        int length = end_col_ - col_;
        return { line_, col_, length };
    }

    // Retorna um token a partir do seu tipo usando a localização atual
    Token make_token(Token_t tok) const {
        return { tok, current_loc() };
    }

    // Retorna um token a partir do seu tipo e localização
    Token make_token(Token_t tok, Loc loc) const {
        return { tok, loc };
    }

    ch32 peek32();
    char advance();
    Token_t accept(Token_t tok);
    Token_t accept2(Token_t a, char ch, Token_t b);
    void skip_useless();

    // Literais numéricos -> numbers.cpp ---------------------------------------

    Token number_token();
    double decimal_part();

    // Literais textuais -> text.cpp -------------------------------------------

    Token text_token();
    char escape(bool &is_escape);

    // Identificadores e palavras-chave -> identifiers.cpp ---------------------

    Token word_token(ch32 start_c);
    Token check_res(const char *res, Token_t tok);
    Token identifier_token(bool upper);
};

#endif // RASCUNHO_SCANNER_H
