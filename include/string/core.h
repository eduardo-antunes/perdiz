#pragma once

#include <stdarg.h>
#include "string/view.h"

// String estilo std::string
typedef struct {
    char *text;
    int len, capacity;
} String;

void string_init(String *str);
void string_free(String *str);

// Acrescenta um único caractere à string
void string_push(String *str, char ch);

// Acrescenta N caracteres de src à string dinâmica
void string_push_str(String *str, const char *src, int n);

// Fornece uma view para os conteúdos da string dinâmica
StringView string_get(const String *str);

// Apaga os conteúdos da string mantendo a mesma capacidade
void string_clear(String *str);

// Sobreescreve a string dinâmica, estilo sprintf
int string_write(String *str, const char *fmt, ...);

// Escreve ao final da string dinâmica, estilo sprintf
int string_append(String *str, const char *fmt, ...);

// Retorna uma cópia dinamicamente alocada dos conteúdos da string
// NOTA lembre-se de desalocar o resultado usando free_mem no campo text
StringView string_copy(const String *str);
