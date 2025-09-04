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
