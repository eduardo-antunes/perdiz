#pragma once

#include <stdio.h>
#include <stddef.h>
#include <stdbool.h>

// Referência constante a uma string
typedef struct {
    const char *text;
    size_t length;
} StringView;

// Inicializa um string view de suas partes individuais
StringView string_view_from_raw(const char *text, size_t length);

// Inicializa um string view de uma string terminada em 0
StringView string_view_init(const char *text);

// Cria um cópia dinamicamente alocada de um string view
StringView string_view_copy(StringView source);

// Checa se duas string views são iguais, pode comparar seus conteúdos
bool string_view_equal(StringView sv1, StringView sv2);

// Checa se a string view tem uma quebra de linha ao final (ignorando o byte
// nulo terminador, caso exista)
bool string_view_endswith_newline(StringView sv);

// Macros para uso com printf
#define STR_VIEW_FMT "%.*s"
#define STR_VIEW_ARG(sv) (int) (sv).length, (sv).text

// -----------------------------------------------------------------------------

// String dinâmica (estilo std::string)
typedef struct {
    char *text;
    size_t length, capacity;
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
StringView string_view_from(String str);
