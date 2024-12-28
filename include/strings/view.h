#pragma once

#include <stddef.h>
#include <stdbool.h>

// Referência constante a uma string
typedef struct {
    const char *text;
    size_t len;
} StringView;

// Inicializa um string view de suas partes individuais
StringView string_view_from_parts(const char *text, size_t len);

// Inicializa um string view de uma string terminada em 0
// O caractere nulo não é incluído no tamanho
StringView string_view_init(const char *text);

// Cria uma cópia dinamicamente alocada de um string view
StringView string_view_copy(StringView source);

// Checa se duas string views são iguais, comparando seus conteúdos
bool string_view_equal(StringView sv1, StringView sv2);

// Checa se duas string views internalizadas são iguais. Envolve meramente
// uma comparação entre ponteiros, mas só funciona se ambas as strings forem
// previamente internalizadas (via StringRepo)
bool string_view_interned_eq(StringView sv1, StringView sv2);

// Checa se a string view tem uma quebra de linha ao final (ignorando o byte
// nulo terminador, caso exista). De utilidade altamente específica
bool string_view_endswith_newline(StringView sv);

// Macros para uso com printf
#define STR_VIEW_FMT "%.*s"
#define STR_VIEW_ARG(sv) (int) (sv).len, (sv).text
