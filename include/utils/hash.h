#pragma once

#include <stddef.h>
#include <stdint.h>
#include "utils/strings.h"

// Simplesmente, uma função de hash para implementações de tabela hash
uint64_t hash_string(const char *text);

// Igual a função hash, mas opera sobre um string view
uint64_t hash_string_view(StringView str);
