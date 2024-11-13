#include "utf8-utils.h"
#include <utf8proc.h>

// A ideia é que esse seja o único módulo que use a biblioteca de UTF-8 de forma
// direta. Isso facilitaria uma mudança posterior da biblioteca, caso necessário
// (seria possível até implementar um decodificador simples aqui)

// Avalia o byte de prefixo para dizer o tamanho da sequência
int utf8::len(char prefix_byte) {
    return utf8proc_utf8class[(utf8proc_uint8_t) prefix_byte];
}

// Fornece o primeiro codepoint da string dada, a não ser que um erro de ocorra.
// Nesse caso, retorna o código de erro da biblioteca de UTF-8 usada
long utf8::get_ch32(const char *text, ch32 *c) {
    auto err = utf8proc_iterate((utf8proc_uint8_t*) text, -1, c);
    if(err < 0) return err;
    return 0;
}

// Conta a quantidade de codepoints na string fornecida
int utf8::count_ch32(const char *text) {
    int i = 0, count = 0;
    while(text[i] != '\0') {
        i += len(text[i]);
        count += 1;
    }
    return count;
}

// Fornece a mensagem de erro correspondente a um código de erro
const char *utf8::errormsg(long err) { return utf8proc_errmsg(err); }

// Predicados sobre codepoints
bool utf8::alpha(ch32 c) { return utf8proc_category_string(c)[0] == 'L'; }
bool utf8::upper(ch32 c) { return utf8proc_isupper(c); }
bool utf8::lower(ch32 c) { return utf8proc_islower(c); }
