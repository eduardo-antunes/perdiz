#include "config.h"
#include "compiler.h"

int main(int argc, char *argv[]) {
    Config config;
    if(config_parse(&config, argc, argv) != 0)
        return 0;

    Compiler perdiz;
    compiler_init(&perdiz, &config);
    int status = compiler_exec(&perdiz);
    compiler_free(&perdiz);
    return status;
}
