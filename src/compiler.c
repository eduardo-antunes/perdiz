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

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "sym.h"
#include "ast.h"
#include "code.h"
#include "diag.h"
#include "config.h"
#include "parser.h"
#include "compiler.h"
#include "sem_check.h"

#include "diag/print.h"
#include "string/repo.h"
#include "def/prog_desc.h"

#include "utils/ansi.h"
#include "utils/memory.h"

#include "projconfig.h"

void compiler_init(Compiler *c, const Config *cfg) {
    c->config = cfg;
    string_repo_init(&c->strings);
}

void compiler_free(Compiler *c) {
    string_repo_free(&c->strings);
}

// Lê completamente um arquivo na memória, retornando seu conteúdo
static char *read_file(const char *filename) {
    FILE *arq = fopen(filename, "rb");
    if(arq == NULL) return NULL;
    fseek(arq, 0, SEEK_END);
    size_t arq_size = ftell(arq);
    rewind(arq);

    char *buffer = get_mem((arq_size + 1) * sizeof(char));
    size_t n = fread(buffer, sizeof(char), arq_size, arq);
    if(n < arq_size) return NULL;
    buffer[n] = '\0'; // terminando com 0 manualmente
    fclose(arq);
    return buffer;
}

static int load_prelude(Compiler *c) {
    char *prelude = read_file(PERDIZ_DATA_DIR "/preludio.prd");
    if(prelude == NULL) {
        fprintf(stderr, COLOR_bright_red "[!] Erro: " COLOR_reset
                "não foi possível carregar o prelúdio\n");
        return 1;
    }
    ParseState p;
    DiagVec diags;
    diag_vec_init(&diags);
    parse_init(&p, c->config, &c->strings, &diags, prelude);
    c->prelude = parse_prog(&p);
    c->prelude_loaded = true;
    program_desc_discard_ast(&c->prelude);

    parse_free(&p);
    diag_vec_free(&diags);
    free_mem(prelude);
    return 0;
}

// -----------------------------------------------------------------------------

static void invoke_cc(const Config *conf);

int compiler_exec(Compiler *c) {
    int status = load_prelude(c);
    if(status != 0) return status;

    char *source = read_file(c->config->in_filename);
    if(source == NULL) {
        fprintf(stderr, COLOR_bright_red "[!] Erro: " COLOR_reset
                "não foi possível abrir o arquivo %s\n",
                c->config->in_filename);
        return 1;
    }
    DiagVec diags;
    diag_vec_init(&diags);
    ParseState parser;
    parse_init(&parser, c->config, &c->strings, &diags, source);
    if(c->prelude_loaded)
        parse_include(&parser, &c->prelude.syms);
    ProgramDesc prog = parse_prog(&parser);
    parse_free(&parser);

    if(c->config->debug) {
        printf("Árvore sintática abstrata:\n");
        ast_print(&prog.ast);
        printf("\nTabela de símbolos:\n");
        st_print(&prog.syms);
    }

    sem_check_all(&prog, &diags); // verificações semânticas adicionais
    if(diags.count > 0)
        diag_vec_print(&diags, c->config->in_filename, source);
    free_mem(source);

    bool has_error = diag_vec_has_error(&diags);
    diag_vec_free(&diags);
    if(!c->config->debug && !has_error) {
        CodeContext code;
        FILE *out = fopen(c->config->c_filename, "w");
        if(out == NULL) {
            fprintf(stderr, COLOR_bright_red "[!] Erro: " COLOR_reset
                    "não foi possível abrir para emissão do código C\n");
            return 1;
        }
        code_ctx_init(&code, prog, out);
        code_gen(&code);
        fclose(out);
    }
    program_desc_free(&prog);
    if(c->config->debug) return 0;

    if(!has_error && c->config->backend == BACKEND_C
            && c->config->invoke_cc)
        invoke_cc(c->config);
    return 0;
}

// -----------------------------------------------------------------------------

// Adeus, portabilidade
#include <errno.h>
#include <unistd.h>
#include <sys/wait.h>

static void could_not_compile(const Config *conf) {
    fprintf(stderr, "[?] Impossível executar o compilador C de forma"
            " automática\n-> Compile manualmente o arquivo %s\n",
            conf->c_filename);
}

static void invoke_cc(const Config *conf) {
    char *const argv[] = {
        "cc",
        (char*) conf->c_filename,
        "-o", (char*) conf->out_filename,
#if PERDIZ_DEV
        "-Ilib", "-Lbuild/lib",
#endif // PERDIZ_DEV
        "-lperdiz_prelude",
        "-lutf8proc",
        "-ggdb",
        NULL,
    };
    pid_t pid = fork();
    if(pid < 0) {
        fprintf(stderr, "fork: %s\n", strerror(errno));
        could_not_compile(conf);
        return;
    }
    if(pid == 0) {
        execvp("cc", argv);
        exit(0);
    }
    int status;
    waitpid(pid, &status, 0);
    if(status != 0) could_not_compile(conf);
}
