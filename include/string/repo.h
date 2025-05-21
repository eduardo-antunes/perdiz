#pragma once

// Ao internalizar strings, apenas uma cópia de cada string distinta é mantida.
// Dessa forma, pode-se afirmar que duas strings internalizadas são iguais
// quando seus endereços são iguais - o que é muito mais veloz do que comparar
// seus conteúdos byte a byte. Esse módulo define um repositório de strings,
// uma estrutura de hashset que se destina a esse propósito

#include <stdbool.h>
#include "string/view.h"
#include "string/arena.h"

typedef struct {
    StringArena arena;
    struct hashed_view *contents;
    int count, capacity;
} StringRepo;

void string_repo_init(StringRepo *sr);
void string_repo_free(StringRepo *sr);

// Internaliza uma string view. Copia seus conteúdos para uma alocação na arena
StringView string_repo_get(StringRepo *sr, StringView sv);

// Checa se uma string view está no repositório
bool string_repo_has(const StringRepo *sr, StringView sv);

// Comparação rápida entre duas strings internalizadas
#define sv_interned_equals(sv1, sv2) ((sv1).text == (sv2).text)
