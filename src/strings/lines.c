#include <stddef.h>
#include <assert.h>
#include <stdbool.h>

#include "strings/lines.h"
#include "strings/core.h"

void line_iter_init(LineIter *iter, const char *text) {
    iter->text = text;
    iter->current_line = 1;
    iter->current_line_len = 0;
    iter->cached_len = false;
}

// Checa se está no final da linha
static bool end_line(char ch) {
    return ch == '\n' || ch == '\r';
}

#define END '\0'

size_t line_iter_current_length(LineIter *iter) {
    // Usa-se um cache simples para tornar essa operação mais rápida
    if(iter->cached_len) return iter->current_line_len;

    size_t j = 0;
    while(!end_line(iter->text[j])) {
        // Estamos na última linha do texto?
        if(iter->text[j] == END) return j;
        j += 1;
    }
    // Quebra de linha estilo DOS
    if(iter->text[j] == '\r' && iter->text[j + 1] == '\n') j += 1;
    j += 1; // inclui a quebra de linha
    // Cache simples aqui
    iter->cached_len = true;
    iter->current_line_len = j;
    return j;
}

#undef END

// Avança para a próxima linha
void line_iter_next(LineIter *iter) {
    iter->text += line_iter_current_length(iter);
    iter->current_line += 1;
    iter->cached_len = false; // mudou a linha
}

// Avança para uma linha específica
void line_iter_goto(LineIter *iter, size_t line) {
    assert(line >= iter->current_line && "[?] Operação line_iter_goto inválida");
    while(iter->current_line < line) line_iter_next(iter);
}

// Fornece a linha atual como um string view e avança para a próxima
StringView line_iter_view(LineIter *iter) {
    return string_view_from_parts(iter->text, line_iter_current_length(iter));
}

