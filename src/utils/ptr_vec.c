#include "utils/ptr_vec.h"

#define VEC_impl
#define VEC_name   PtrVec
#define VEC_type   void*
#define VEC_(name) ptr_vec_##name
#include "data/vec.h"

#define ARENA_impl
#define ARENA_name      PtrVecArena
#define ARENA_type      PtrVec
#define ARENA_(name)    ptr_vec_arena_##name
#define ARENA_elem_init ptr_vec_init
#define ARENA_elem_free ptr_vec_free
#include "data/arena.h"
