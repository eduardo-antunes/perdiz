#pragma once

#include <stddef.h>

typedef struct {
    size_t line, col;
    size_t visual_length;
} Loc;

int loc_cmp(Loc a, Loc b);
void loc_extend(Loc *recv, Loc src);
