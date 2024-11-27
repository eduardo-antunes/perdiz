#include <stdio.h>
#include <stdlib.h>

#include "debug.h"
#include "diagnostics.h"

// Carrega os conteúdos de um arquivo
static char *read_file(const char *path) {
    FILE *arq = fopen(path, "rb");
    if(arq == NULL) {
        fprintf(stderr, "[!] Arquivo '%s' não pôde ser aberto\n", path);
        exit(74);
    }
    fseek(arq, 0, SEEK_END);
    size_t arq_size = ftell(arq);
    rewind(arq);

    char *buffer = malloc(arq_size + 1);
    if(buffer == NULL) exit(64);
    size_t n = fread(buffer, sizeof(char), arq_size, arq);
    if(n < arq_size) {
        fprintf(stderr, "[!] Arquivo '%s' não pôde ser totalmente lido\n", path);
    }
    buffer[n] = '\0'; // terminando com 0 manualmente
    fclose(arq);
    return buffer;
}

int main(int argc, char *argv[]) {
    const char *filename = "entrada.rasc";
    if(argc > 1) filename = argv[1];

    const char *source = read_file(filename);
    DiagContext context = {
        .log = stdout,
        .filename = filename,
    };

    tokenize(source, &context); // para testes do scanner
    return 0;
}
