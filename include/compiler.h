#pragma once

#include <stdbool.h>

#include "config.h"
#include "string/repo.h"
#include "def/prog_desc.h"

// Representação de uma instância do compilador
typedef struct {
    const Config *config;
    StringRepo strings;

    bool prelude_loaded;
    ProgramDesc prelude;
} Compiler;

void compiler_init(Compiler *c, const Config *cfg);
void compiler_free(Compiler *c);

// Carrega o prelúdio da linguagem. Ele é automaticamente importado em
// todos os arquivos processados a partir da chamada
void compiler_load_prelude(Compiler *c);

// Executa o compilador para um arquivo dado
void compiler_run(Compiler *c, const char *filename);
