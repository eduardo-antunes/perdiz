#pragma once

#include <stdbool.h>

// Aos que virão depois de mim:
// TODO adicionar LLVM
typedef enum {
    BACKEND_C = 0,
} Backend;

typedef struct {
    char *out_filename;

    Backend backend;
    bool verbose;   // imprime estruturas internas do compilador
    bool invoke_cc; // invoca o compilador de C de maneira automática
} Config;

// Inicializa configuração padrão
void config_default(Config *conf);

// Inicializa configuração do compilador, processando linha de comando
void config_init(Config *conf, int argc, char *argv[]);
