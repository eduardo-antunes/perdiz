#pragma once

#include <stddef.h>
#include "string/view.h"

// Vetor dinâmico de string views
typedef struct {
    StringView *contents;
    size_t count, capacity;
} StringVec;

void string_vec_init(StringVec *vec);
void string_vec_free(StringVec *vec);
void string_vec_push(StringVec *vec, StringView sv);
