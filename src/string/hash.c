#include <stddef.h>
#include <stdint.h>

#include "string/hash.h"

// O algoritmo implementado aqui é o clássico FNV-1a de 64 bits. É um algoritmo
// razoavelmente decente, bastante conciso e direto ao ponto

#define FNV_OFFSET 14695981039346656037UL
#define FNV_PRIME  1099511628211UL

uint64_t hash_sv(StringView sv) {
    uint64_t hash = FNV_OFFSET;
    for (int i = 0; i < sv.len && sv.text[i] != '\0'; ++i) {
        hash ^= (uint64_t)(unsigned char)(sv.text[i]);
        hash *= FNV_PRIME;
    }
    return hash;
}

#undef FNV_PRIME
#undef FNV_OFFSET
