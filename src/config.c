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
#include <string.h>

#include "config.h"
#include "projconfig.h"
#include "utils/ansi.h"

#define _GNU_SOURCE
#include <getopt.h>

static struct option long_options[] = {
    { "help"   , no_argument      , 0, 'h' },
    { "version", no_argument      , 0, 'V' },
    { "backend", required_argument, 0, 'B' },
    { "debug"  , no_argument      , 0, 'd' },
    { 0        , 0                , 0, 0   },
};

static void config_help(const char *name) {
    printf("Modo de uso: %s [opções] <entrada>.prd\n", name);
    printf("Opções:\n"
            "  -h, --help       Imprime essa mensagem\n"
            "  -V, --version    Imprime a versão e informações de direitos autorais\n"
            "  -o <saída>       Nome do arquivo de saída. Padrão: <entrada>\n"
            "  -C               Emite arquivo C em vez de executável\n"
            "  --backend=<back> Backend usado para gerar código. Padrão: C\n"
            "  --debug          Imprime estruturas internas do compilador\n"
          );
}

static void config_version() {
    printf("perdiz " VERSION "\n"
           "Copyright (C) 2025  Eduardo Antunes S. Vieira <eduardoantunes986@gmail.com>\n"
           "Esse programa é software livre (licença: GNU GPL v3); veja o código-fonte\n"
           "para as condições de cópia. Ele é distribuído com a esperança de ser útil,\n"
           "mas SEM NENHUMA GARANTIA de qualquer natureza.\n\n");
}

// Extrai o nome base de um caminho
static void get_basename(const char *path, char *output) {
    char dup[BUF_SIZE];
    strncpy(dup, path, BUF_SIZE - 1);

    const char *sep = "/";
    char *tail = dup, *ptr = strtok(dup, sep);
    while(ptr != NULL) {
        tail = ptr;
        ptr = strtok(NULL, sep);
    }
    strncpy(output, tail, BUF_SIZE - 1);
    output[strcspn(output, ".")] = 0;
}

// -----------------------------------------------------------------------------

void config_default(Config *conf) {
    strcpy(conf->in_filename  , "");
    strcpy(conf->out_filename , "");
    strcpy(conf->c_filename   , "");
    conf->backend = BACKEND_C;
    conf->debug = false;
    conf->invoke_cc = true;
}

int config_parse(Config *conf, int argc, char *argv[]) {
    config_default(conf);
    bool set_out_name = false;
    while(true) {
        int ch = getopt_long(argc, argv, ":hVo:CB:", long_options, NULL);
        if(ch == -1) break;
        switch(ch) {
        case '?':
            fprintf(stderr, COLOR_bright_red "[!] Erro: " COLOR_reset);
            if(optopt)
                fprintf(stderr, "opção -%c não reconhecida\n", optopt);
            else
                fprintf(stderr, "opção %s não reconhecida\n", argv[optind - 1]);
            config_help(argv[0]);
            return 1;
        case ':':
            fprintf(stderr, COLOR_bright_red "[!] Erro: " COLOR_reset
                    "opção -%c requer um argumento\n", optopt);
            config_help(argv[0]);
            return 1;

        case 'h':
            config_help(argv[0]);
            return 1;
        case 'V':
            config_version();
            return 1;
        case 'o':
            set_out_name = true;
            strncpy(conf->out_filename, optarg, BUF_SIZE - 1);
            break;
        case 'C':
            conf->invoke_cc = false;
            break;
        case 'B':
            if(strcmp(optarg, "c") != 0) {
                fprintf(stderr, COLOR_bright_red "[!] Error: " COLOR_reset
                        "backend não reconhecido. Backends suportados: c\n");
                return 1;
            }
            break;
        case 'd':
            conf->debug = true;
            break;
        }
    }
    if(argv[optind] == NULL) {
        fprintf(stderr, COLOR_bright_red "[!] Erro: " COLOR_reset
                "faltou o nome do arquivo de entrada\n");
        config_help(argv[0]);
        return 1;
    }
    if(argv[optind + 1] != NULL) {
        fprintf(stderr, COLOR_bright_red "[!] Erro: " COLOR_reset
                "excesso de argumentos\n");
        config_help(argv[0]);
        return 1;
    }
    strncpy(conf->in_filename, argv[optind], BUF_SIZE - 1);

    if(!set_out_name)
        get_basename(conf->in_filename, conf->out_filename);

    if(!conf->invoke_cc) {
        strncpy(conf->c_filename, conf->out_filename, BUF_SIZE - 1);
        if(!set_out_name)
            strncat(conf->c_filename, ".c",
                    BUF_SIZE - strlen(conf->out_filename) - 1);
    } else {
        const char *temp_dir = "/tmp/";
        int t = strlen(temp_dir);
        strncpy(conf->c_filename, temp_dir, BUF_SIZE - 1);
        strncat(conf->c_filename, conf->out_filename, BUF_SIZE - t - 1);
        strncat(conf->c_filename, ".c",
                BUF_SIZE - t - strlen(conf->out_filename) - 1);
    }
    return 0;
}
