#include <stddef.h>
#include <stdint.h>

#include "strings/hash.h"

// O algoritmo implementado aqui é o clássico FNV-1a de 64 bits. É um algoritmo
// razoavelmente decente, bastante conciso e direto ao ponto.

#define FNV_OFFSET 14695981039346656037UL
#define FNV_PRIME  1099511628211UL

uint64_t hash_string(const char *text) {
    uint64_t hash = FNV_OFFSET;
    for (size_t i = 0; text[i] != '\0'; ++i) {
        hash ^= (uint64_t)(unsigned char)(text[i]);
        hash *= FNV_PRIME;
    }
    return hash;
}

uint64_t hash_string_view(StringView str) {
    uint64_t hash = FNV_OFFSET;
    for (size_t i = 0; i < str.length && str.text[i] != '\0'; ++i) {
        hash ^= (uint64_t)(unsigned char)(str.text[i]);
        hash *= FNV_PRIME;
    }
    return hash;
}

#undef FNV_PRIME
#undef FNV_OFFSET
