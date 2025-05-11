#include <stdio.h>
#include <stdlib.h>
#include "utils/memory.h"

void *realloc_mem(void *ptr, size_t n, size_t size) {
    if(n == 0 || size == 0) {
        if(ptr != NULL) free(ptr);
        return NULL;
    }
    void *new_ptr = realloc(ptr, n * size);
    if(new_ptr == NULL) {
        // Encerrar o programa quando não há memória suficiente para sua
        // operação é o mais razoável a fazer no nosso caso
        fprintf(stderr, "[?] Erro: falta de memória\n");
        exit(64); // código de saída específico
    }
    return new_ptr;
}
