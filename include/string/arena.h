#pragma once

// "Mas e a arena genérica em data/arena.h?", você talvez se pergunte
// A arena de strings tem uma implementação e interface diferentes das demais

#include "string/view.h"

// Simples arena de strings imutáveis, usada no repositório
typedef struct {
    struct string_region *first, *last;
    int capacity;
} StringArena;

void string_arena_init(StringArena *ar);
void string_arena_free(StringArena *ar);

// Copia o conteúdo de uma string view para uma nova alocação de memória dentro
// da arena. Não acrescenta um byte nulo ao final. Retorna uma nova string view
// que serve de referência permanente para a cópia na arena
StringView string_arena_alloc(StringArena *ar, StringView src);
