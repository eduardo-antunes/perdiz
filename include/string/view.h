#pragma once

// Define o tipo string view, uma referência imutável a uma string que inclui o
// seu tamanho. Referências desse tipo são usadas constantemente em todo o
// compilador, e geralmente apontam para strings internalizadas em um
// repositório de strings (veja strings/repo.h)

#include <stddef.h>
#include <stdbool.h>

typedef struct {
    const char *text;
    int len;
} StringView;

// Usado para imprimir string views com %s
// Observe que a view deverá apontar para uma string C válida
// Caso esse não seja o caso, utilize %.*s com precisão len
#define SV_fmt(sv) ((sv).text)

// Desaloca uma string view cujos conteúdos foram dinamicamente alocados
#define SV_free(sv) free_mem((void*)((sv).text))

StringView sv_init(const char *text, int length);
bool sv_equals(StringView sv1, StringView sv2);

// Conveniência para criação de views de strings terminadas em 0; usa strlen
// para calcular o tamanho. O byte nulo não é incluso
StringView sv_from(const char *text);
