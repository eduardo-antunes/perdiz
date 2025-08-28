#pragma once

#include <stdbool.h>

#define BUF_SIZE 1024

// Aos que virão depois de mim:
// TODO adicionar LLVM
typedef enum {
    BACKEND_C = 0,
} Backend;

typedef struct {
    char in_filename[BUF_SIZE];  // nome do arquivo de entrada
    char out_filename[BUF_SIZE]; // nome do binário final
    char c_filename[BUF_SIZE];   // nome do arquivo C intermediário

    Backend backend; // backend de geração de código de máquina
    bool debug;      // imprime estruturas internas do compilador
    bool invoke_cc;  // invoca o compilador de C de maneira automática
} Config;

// Inicializa configuração padrão. Usado como base em config_parse e também
// como uma configuração "mock" em depuração
void config_default(Config *conf);

// Processa a configuração dada na linha de comando. Caso seu retorno seja
// diferente de 0, o programa deve sair de imediato
int config_parse(Config *conf, int argc, char *argv[]);
