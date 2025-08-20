#include "config.h"

// Inicializa configuração com valores padrão
void config_default(Config *conf) {
    conf->out_filename = "a.out";
    conf->backend = BACKEND_C;
    conf->verbose = false;
    conf->cg = true;
}

void config_init(Config *conf, int argc, char *argv[]) {
    // TODO processar linha de comando
    config_default(conf);
}
