#ifndef RASCUNHO_SCANNER_H
#define RASCUNHO_SCANNER_H

#include <memory>
#include <queue>
#include <string_view>
#include <utf8proc.h>

#include "str.h"
#include "tokens.h"
#include "diagnostics.h"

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

    // Fornece o primeiro diagnóstico não inspecionado até agora ou null, caso
    // todos jáo tenham sido
    std::unique_ptr<Diagnostic> diag();

private:
    String_repo &strings_; // repositório de strings literais
    const char *start_;    // referência ao caractere atual no código
    int length_;           // tamanho do texto do último token, em bytes
    int col_, end_col_;    // colunas de início e final do último token
    int line_;             // linha do último token

    double real_;  // valor do último literal real
    int integral_; // valor do último literal inteiro/lógico
    Str texto_;    // identificador do último texto internalizado

    // Conjunto de diagnósticos gerados até agora
    std::queue<std::unique_ptr<Diagnostic>> diags_;

    // Retorna o caractere atual no código
    char peek() const { return start_[length_]; }

    // Retorna a localização atual
    Loc loc() const { return { line_, col_, end_col_ }; }

    // Retorna um token a partir do seu tipo usando a localização atual
    Token make_token(Token_t t) const { return { t, loc() }; }

    // Constrói e acrescenta um diagnóstico à lista
    template<typename T, typename... Args>
    void report(Args... args) {
        auto diag = std::make_unique<T>(std::forward<Args>(args)...);
        diags_.push(std::move(diag));
    }

    ch32 peek32();
    char advance();
    Token_t accept2(Token_t a, char ch, Token_t b);

    Token_t number_token();
    double decimal_part();

    Token text_token();
    char escape(bool &esc);

    Token_t word_token(ch32 start_c);
    Token_t check_res(const char *res, Token_t tok);
    Token_t identifier_token(bool upper);

    void skip_useless();
};

// Diagnósticos léxicos
namespace scan_diag {

    // Erro de codificação UTF-8. Provavelmente o erro mais irrecuperável
    class bad_utf8 : public Error {
    public:
        bad_utf8(Loc loc, utf8proc_ssize_t error_code)
            : Error(loc), error_code_(error_code) {}

    private:
        utf8proc_ssize_t error_code_;
        std::string message() const;
    };

    // Caractere não reconhecido
    class unrecognized : public Error {
    public:
        unrecognized(Loc loc, std::string_view unrecog)
            : Error(loc), ch_(unrecog) {}

    private:
        std::string_view ch_;
        std::string message() const;
    };

    // Literal de texto foi aberto, mas não fechado
    class bad_text : public Error {
    public:
        bad_text(Loc loc): Error(loc) {}

    private:
        std::string message() const;
    };

    // Sequência de escape inexistente foi usada
    class fake_escape_sequence : public Warning {
    public:
        fake_escape_sequence(Loc loc, std::string_view esc)
            : Warning(loc), escape_(esc) {}

    private:
        std::string_view escape_;
        std::string message() const;
    };

};

#endif // RASCUNHO_SCANNER_H
