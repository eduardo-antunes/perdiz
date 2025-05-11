#pragma once

#define VEC_decl
#define VEC_name   StringVec
#define VEC_type   StringView
#define VEC_(name) string_vec_##name
#include "string/view.h" // IWYU pragma: keep
#include "data/vec.h"
