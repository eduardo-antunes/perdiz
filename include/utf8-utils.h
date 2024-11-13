#ifndef RASCUNHO_UTF8_UTILS_H
#define RASCUNHO_UTF8_UTILS_H

// A codificação UTF-8 é exigida no código-fonte processado pelo compilador. Ao
// lidar com aspectos de baixo nível de processamento de texto, é necessário
// lidar com isso diretamente. Os utilitários aqui definidos oferecem essa
// funcionalidade. São definidos sobre a biblioteca utf8proc.h, mas poderiam
// igualmente utilizar outra biblioteca

#include <cstdint>
using ch32 = int32_t; // "caractere de 32 bits" -> codepoint unicode

namespace utf8 {
    using error_t = long; // tipo dos códigos de erro

    // Avalia o byte de prefixo para dizer o tamanho da sequência, em bytes
    int len(char prefix_byte);

    // Fornece o primeiro codepoint da string dada, a não ser que um erro ocorra.
    // Nesse caso, retorna o código de erro da biblioteca de UTF-8 usada
    error_t get_ch32(const char *text, ch32 *c);

    // Conta a quantidade de codepoints na string fornecida
    int count_ch32(const char *text);

    // Fornece a mensagem de erro correspondente a um código de erro
    const char *errormsg(error_t err);

    // Predicados sobre codepoints
    bool alpha(ch32 c); // codepoint é alfabético?
    bool upper(ch32 c); // codepoint é uma letra maiúscula?
    bool lower(ch32 c); // codepoint é uma letra minúscula
}

#endif // RASCUNHO_UTF8_UTILS_H
