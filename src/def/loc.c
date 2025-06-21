#include "def/loc.h"

Loc loc_init(int line, int col, int visual_length) {
    return (Loc){ .line = line, .col = col, .visual_length = visual_length };
}

int loc_compare(Loc a, Loc b) {
    if(a.line < b.line) return -1;
    if(a.line > b.line) return +1;
    if(a.col < b.col) return -1;
    if(a.col > b.col) return +1;
    if(a.visual_length < b.visual_length) return -1;
    if(a.visual_length > b.visual_length) return +1;
    return 0; // exatamente iguais
}

void loc_extend(Loc *recv, Loc src) {
    if(recv->line != src.line) return;
    if(recv->col > src.col) recv->col = src.col;
    recv->visual_length = (src.col - recv->col) + src.visual_length;
}

#define VEC_impl
#define VEC_name   LocVec
#define VEC_type   Loc
#define VEC_(name) loc_vec_##name
#include "data/vec.h"
