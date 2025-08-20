#include "config.h"
#include "compiler.h"

int main(int argc, char *argv[]) {
    const char *filename = "entrada.prd";
    if(argc > 1) filename = argv[1];

    Config config;
    config_init(&config, argc, argv);
    config.verbose = true;
    config.cg = false;

    Compiler c;
    compiler_init(&c, &config);
    compiler_load_prelude(&c);
    compiler_run(&c, filename);
    return 0;
}
