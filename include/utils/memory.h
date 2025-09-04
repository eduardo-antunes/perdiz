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

#pragma once

#include <stddef.h>

// Canivete suíço; realoca uma região de memória para n * size bytes, alocando-a
// caso necessário e encerrando o programa caso um erro de alocação ocorra (isso
// dá a garantia que seu retorno será sempre um ponteiro válido).
// NOTA prefira essa função a malloc e companhia
void *realloc_mem(void *ptr, size_t n, size_t size);

#define free_mem(ptr) realloc_mem(ptr, 0, 0)
#define get_mem(size) realloc_mem(NULL, 1, size)
#define get_array_mem(n, size) realloc_mem(NULL, n, size)
