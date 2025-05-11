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
