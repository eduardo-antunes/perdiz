#pragma once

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
void string_push_n(String *str, const char *src, int n);

// Fornece uma view para os conteúdos da string dinâmica
StringView string_get_view(String str);
