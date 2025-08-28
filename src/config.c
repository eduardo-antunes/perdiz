#include <string.h>

#include "config.h"

void config_default(Config *conf) {
    strcpy(conf->out_filename, "perdiz_a.out");
    strcpy(conf->c_filename, "/tmp/perdiz_out.c");

    conf->backend = BACKEND_C;
    conf->verbose = false;
    conf->invoke_cc = true;
}

void config_init(Config *conf, int argc, char *argv[]) {
    config_default(conf);
}
