#ifndef RASCUNHO_SCANNER_H
#define RASCUNHO_SCANNER_H

#include <utf8proc.h>
#include <string_view>

#include "tokens.h"
#include "symbols.h"

// 32 bits são usados para representar code points de Unicode. Para a língua
// portuguesa, eles fornecem uma abstração quase 100% adequada para caracteres.
// O tipo ch32 é fornecido pela utf8proc e armazena um codepoint
using ch32 = utf8proc_int32_t;

// Analisador léxico
class Scanner {
public:
    const char *start; // referência ao caractere atual no código
    double real;       // valor numérico do último token real
    int integral;      // valor numérico do último token inteiro
    int length;        // tamanho do texto do último token, em bytes
    int col, end_col;  // colunas de início e final do último token
    int line;          // linha do último token

    Scanner(const char *source_code, StringInterner &identifiers)
        : start(source_code), real(0), integral(0), length(0),
        col(1), end_col(1), line(1), identifiers(identifiers) {}

    // Analisa o código a partir da última posição e gera um único token,
    // avançando o scanner no processo
    Token get_token();

    // Retorna texto do último token como um string view
    std::string_view peek_text() const {
        return std::string_view(start, length);
    };

    // Analisa todo o código restante a partir da última posição, imprimindo
    // os tokens gerados de forma legível
    void tokenize_all();

private:
    StringInterner &identifiers;

    char peek() const { return start[length]; } // retorna caractere atual

    ch32 peek32() const;
    char advance();
    Token accept2(Token a, char ch, Token b);

    Token number_token();
    double decimal_part();

    Token word_token(ch32 start_c);
    Token check_res(const char *res, Token tok);
    Token identifier_token(bool upper);

    void skip_useless();
};

#endif // RASCUNHO_SCANNER_H
