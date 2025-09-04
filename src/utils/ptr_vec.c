/*
Esse arquivo é parte do compilador da linguagem perdiz.
Copyright (C) 2025  Eduardo Antunes S. Vieira <eduardoantunes986@gmail.com>

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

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
