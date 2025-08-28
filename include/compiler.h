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

// Executa o compilador, retornando um código de saída
int compiler_exec(Compiler *c);
