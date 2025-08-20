#pragma once

#include <stdbool.h>

typedef enum {
    BACKEND_C = 0,
} Backend;

typedef struct {
    const char *out_filename;
    Backend backend;
    bool verbose, cg;
} Config;

// Inicializa configuração padrão
void config_default(Config *conf);

// Inicializa configuração do compilador, processando linha de comando
void config_init(Config *conf, int argc, char *argv[]);
