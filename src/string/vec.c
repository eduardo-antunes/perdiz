#include "string/vec.h"

#define VEC_impl
#define VEC_name   StringVec
#define VEC_type   StringView
#define VEC_(name) string_vec_##name
#include "string/core.h" // IWYU pragma: keep
#include "string/view.h" // IWYU pragma: keep
#include "data/vec.h"
