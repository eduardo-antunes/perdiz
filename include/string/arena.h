#pragma once

#include <stddef.h>
#include "string/view.h"

// Simples arena de strings imutáveis, usada no repositório
typedef struct {
    struct string_region *first, *last;
    size_t total_capacity;
} StringArena;

void string_arena_init(StringArena *ar);
void string_arena_free(StringArena *ar);

// Copia o conteúdo de uma string view para uma nova alocação de memória dentro
// da arena. Não acrescenta um byte nulo ao final. Retorna uma nova string view
// que serve de referência permanente para a cópia na arena
StringView string_arena_alloc(StringArena *ar, StringView src);
