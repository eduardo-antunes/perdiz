#include <stdio.h>
#include <string.h>

#include "config.h"
#include "utils/ansi.h"

#define _GNU_SOURCE
#include <getopt.h>

static struct option long_options[] = {
    { "help"   , no_argument      , 0, 'h' },
    { "backend", required_argument, 0, 'B' },
    { "debug"  , no_argument      , 0, 'd' },
    { 0        , 0                , 0, 0   },
};

static void config_help(const char *name) {
    printf("Modo de uso: %s [opções] <entrada>.prd\n", name);
    printf("Opções:\n"
            "  -h, --help                 Imprime essa mensagem\n"
            "  -o <saída>                 Nome do arquivo de saída. Padrão: <entrada>\n"
            "  -C                         Emite arquivo C em vez de executável\n"
            "  -B <back> --backend=<back> Backend usado para gerar código. Padrão: C\n"
            "  --debug                    Imprime estruturas internas do compilador\n"
          );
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
        int ch = getopt_long(argc, argv, ":ho:CB:", long_options, NULL);
        if(ch == -1) break;
        switch(ch) {
            case '?':
                fprintf(stderr, COLOR_bright_red "[!] Erro: " COLOR_reset
                        "opção -%c não reconhecida\n", optopt);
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
