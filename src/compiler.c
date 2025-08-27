#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "config.h"
#include "sym.h"
#include "ast.h"
#include "code.h"
#include "diag.h"
#include "parser.h"
#include "compiler.h"

#include "diag/print.h"
#include "string/repo.h"
#include "def/prog_desc.h"

#include "utils/ansi.h"
#include "utils/memory.h"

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

void compiler_load_prelude(Compiler *c) {
    char *prelude = read_file("lib/prelude.prd");
    if(prelude == NULL) {
        fprintf(stderr, COLOR_bright_red "[!] Erro: " COLOR_reset
                "não foi possível carregar o prelúdio");
        return;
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
}

// -----------------------------------------------------------------------------

#ifdef _WIN32
# define TEMP_C_FILE "out.c"
#else
# define TEMP_C_FILE "/tmp/perdiz_out.c"
#endif // _WIN32

// Invoca o compilador de C sobre o arquivo de C gerado, fazendo a ligação
// apropriada com o prelúdio e as dependências da linguagem
static void invoke_cc(char *out_filename);

void compiler_run(Compiler *c, const char *filename) {
    char *source = read_file(filename);
    if(source == NULL) {
        fprintf(stderr, COLOR_bright_red "[!] Erro: " COLOR_reset
                "não foi possível abrir o arquivo %s\n", filename);
        return;
    }
    DiagVec diags;
    diag_vec_init(&diags);
    ParseState parser;
    parse_init(&parser, c->config, &c->strings, &diags, source);
    if(c->prelude_loaded)
        parse_include(&parser, &c->prelude.syms);
    ProgramDesc prog = parse_prog(&parser);
    parse_free(&parser);

    if(c->config->verbose) {
        printf("Árvore sintática abstrata:\n");
        ast_print(&prog.ast);
        printf("\nTabela de símbolos:\n");
        st_print(&prog.syms);
    }

    st_check_functions(&prog.syms, &diags);
    if(diags.count > 0)
        diag_vec_print(&diags, filename, source);
    free_mem(source);

    bool has_error = diag_vec_has_error(&diags);
    diag_vec_free(&diags);
    if(!has_error) {
        CodeContext code;
        FILE *out = fopen(TEMP_C_FILE, "w");
        if(out == NULL) {
            fprintf(stderr, COLOR_bright_red "[!] Erro: " COLOR_reset
                    "não foi possível abrir para emissão do código C\n");
            return;
        }
        code_ctx_init(&code, prog, out);
        code_gen(&code);
        fclose(out);
    }
    program_desc_free(&prog);

    if(!has_error && c->config == BACKEND_C && c->config->invoke_cc)
        invoke_cc(c->config->out_filename);
}

// -----------------------------------------------------------------------------

static void invoke_cc(char *out_filename) {
# ifdef _WIN32
    fprintf(stderr, "Invocar automaticamente o compilador de C não é suportado"
            " no Windows.\nÉ necessário compilar manualmente. "
            "Consulte a documentação\n");
    return;
# else
#include <errno.h>
#include <unistd.h>
#include <sys/wait.h>
    const char *err_msg = "A invocação automática do compilador C falhou\n"
        "O arquivo C gerado encontra-se em" TEMP_C_FILE "\n";
    char *const argv[] = {
        "cc",
        TEMP_C_FILE,
        "-o", out_filename,
        "-I", "lib",
        "-L", "lib",
        "-l:prelude.so",
        "-lutf8proc",
        NULL,
    };
    pid_t pid = fork();
    if(pid == 0) {
        execvp("cc", argv);
        exit(0);
    } else if(pid > 0) {
        int status;
        waitpid(pid, &status, 0);
        if(status != 0) {
            fprintf(stderr, "%s", err_msg);
        }
    } else fprintf(stderr, "fork: %s\n%s", strerror(errno), err_msg);
# endif // _WIN32
}

