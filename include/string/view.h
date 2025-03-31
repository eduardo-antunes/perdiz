#pragma once

// Define o tipo string view, uma referência imutável a uma string que inclui o
// seu tamanho. Referências desse tipo são usadas constantemente em todo o
// compilador, e geralmente apontam para strings internalizadas em um
// repositório de strings (veja strings/repo.h)

#include <stddef.h>
#include <stdbool.h>

typedef struct {
    const char *text;
    size_t length;
} StringView;

#define SV_FMT "%.*s"
#define SV_ARG(sv) (int)(sv).length,(sv).text

StringView sv_init(const char *text, size_t length);
bool sv_equals(StringView sv1, StringView sv2);

// Conveniência para criação de views de strings terminadas em 0; usa strlen
// para calcular o tamanho. O byte nulo não é incluso
StringView sv_from(const char *text);

