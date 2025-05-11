#include "utils/ptr_vec.h"

#define VEC_impl
#define VEC_name   PtrVec
#define VEC_type   void*
#define VEC_(name) ptr_vec_##name
#include "data/vec.h"

#define ARENA_impl
#define ARENA_name   PtrVecArena
#define ARENA_type   PtrVec
#define ARENA_(name) ptr_vec_arena_##name
#define ARENA_elem_init(e) ptr_vec_init(e)
#define ARENA_elem_free(e) ptr_vec_free(e)
#include "data/arena.h"
