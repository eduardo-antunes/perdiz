#pragma once

#include <stdio.h>
#include <stddef.h>
#include <stdbool.h>

#include "strings/view.h"

// String dinâmica (estilo std::string)
typedef struct {
    char *text;
    size_t len, capacity;
} String;

void string_init(String *str);

void string_free(String *str);

// Acrescenta um caractere ao final de uma String
void string_push(String *str, char ch);

// Acrescenta uma view "desconstruída" ao final de uma String
void string_push_n(String *str, const char *text, int n);

// Acrescenta uma string terminada em 0 ao final de uma String
void string_push_str(String *str, const char *text);

// Acrescenta uma view ao final de uma String
void string_push_view(String *str, StringView source);

// Fornece uma view de uma String
StringView string_get_view(String str);
