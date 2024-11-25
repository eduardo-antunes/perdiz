#pragma once

#include <stddef.h>
#include "utils/strings.h"

// Ao internalizar strings, apenas uma cópia de cada string distinta é mantida.
// Dessa forma, pode-se afirmar que duas strings internalizadas são iguais
// quando seus endereços são iguais - o que é muito mais veloz do que comparar
// seus conteúdos byte a byte.

// Para atingir esse efeito, usa-se essencial um hash set.

typedef struct {
    StringView **buckets; // strings internalizadas ("baldes")
    size_t count, capacity;
} StringRepo;

void string_repo_init(StringRepo *repo);

void string_repo_free(StringRepo *repo);

// Internaliza uma string terminada em 0
const StringView *string_repo_get(StringRepo *repo, const char *text);

// Internaliza uma string view
const StringView *string_repo_get_view(StringRepo *repo, StringView str);

// Internaliza uma String, assumindo propriedade de sua memória
const StringView *string_repo_get_owned(StringRepo *repo, String str);
