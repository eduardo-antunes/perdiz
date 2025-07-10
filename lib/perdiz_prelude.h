#ifndef __perdiz_PRELUDE_H
#define __perdiz_PRELUDE_H

#include <string.h>
#include <stddef.h>
#include <stdbool.h>
#include <inttypes.h>

// Utilitários gerais ----------------------------------------------------------

// Reporta um erro em tempo de execução
void __perdiz_erro(const char *msg);

// Manipulação de texto --------------------------------------------------------

typedef int32_t __perdiz_carac;
typedef struct {
    const char *text;
    size_t len;
} __perdiz_texto;

#define __perdiz_make_texto(texto) \
    (__perdiz_texto){ .text = texto, .len = strlen(texto) }

// Calcula o tamanho em bytes do codepoint que começa no i-ésimo byte
size_t __perdiz_len_utf8(__perdiz_texto texto, size_t i);

// Retorna o codepoint que começa no i-ésimo byte
__perdiz_carac __perdiz_getch32(__perdiz_texto texto, size_t i);

#endif // __perdiz_PRELUDE_H
