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
