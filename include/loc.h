#pragma once

#include <stddef.h>

typedef struct {
    size_t line, col;
    size_t visual_length;
} Loc;

int compare_locations(Loc a, Loc b);

void add_locations(Loc *recv, Loc src);
