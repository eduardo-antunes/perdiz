#ifndef RASCUNHO_SCANNER_H
#define RASCUNHO_SCANNER_H

#include <cstdint>
#include "tokens.h"
#include "utf8proc.h"

// 32 bits são usados para representar code points de Unicode. Para a língua
// portuguesa, eles fornecem uma abstração quase 100% adequada para caracteres.
// O tipo ch32 é fornecido pela utf8proc e armazena um codepoint
typedef utf8proc_int32_t ch32;

// Analisador léxico
class Scanner {
public:
    const char *start; // referência ao caractere atual no código
    double real;       // double correspondente ao último token real
    uint32_t integral; // inteiro correspondente ao último token inteiro/lógico
    int length;        // tamanho do texto do último token, em bytes
    int col, end_col;  // colunas de início e de final do último token
    int line;          // linha atual

    Scanner(const char *source_code)
        : start(source_code), real(0), integral(0), length(0),
        col(1), end_col(1), line(1) {}

    // Analisa o código a partir da última posição e gera um único token,
    // avançando o scanner no processo
    Token get_token();

    // Analisa todo o código restante a partir da última posição, imprimindo
    // os tokens gerados de forma legível
    void tokenize_all();

private:
    char peek() { return start[length]; } // retorna caractere atual

    ch32 peek32();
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
