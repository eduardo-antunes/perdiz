#pragma once

#include <stddef.h>

// Canivete suíço; realoca uma região de memória para n * size bytes, alocando-a
// caso necessário e encerrando o programa caso um erro de alocação ocorra (isso
// dá a garantia que seu retorno será sempre um ponteiro válido)
void *reallocate(void *ptr, size_t n, size_t size);

// Retorna um ponteiro para uma estrutura do tipo dado, alocada
#define get_new(type) reallocate(NULL, 1, sizeof(type))

// Retorna um ponteiro para um novo vetor do tipo e tamanho dados, alocado
#define get_new_array(n, type) reallocate(NULL, n, sizeof(type))

// Desaloca memória alocada com reallocate. NOTA: no momento, só o que isso
// faz realmente é chamar a função free de stdlib. No entanto, caso a estratégia
// de gerência de memória mude no futuro (para usar um alocador customizado, por
// exemplo), isso pode não ser mais o caso
#define free_mem(ptr) reallocate(ptr, 0, 0)
