#include <stdio.h>
#include <stdlib.h>

#include "ast/expr/arena.h"
#include "ast/expr/init_utils.h"
#include "ast/pretty_print/core.h"

#include "diagnostics/pretty_print/core.h"
#include "diagnostics/vec.h"
#include "parser.h"
#include "debug.h"
#include "strings/repo.h"

static void section(const char *title) {
    printf("%s\n---------------------------------------\n", title);
}

// Carrega os conteúdos de um arquivo
static char *read_file(const char *path) {
    FILE *arq = fopen(path, "rb");
    if(arq == NULL) {
        fprintf(stderr, "[!] Arquivo '%s' não pôde ser aberto\n", path);
        exit(74);
    }
    fseek(arq, 0, SEEK_END);
    size_t arq_size = ftell(arq);
    rewind(arq);

    char *buffer = malloc(arq_size + 1);
    if(buffer == NULL) exit(64);
    size_t n = fread(buffer, sizeof(char), arq_size, arq);
    if(n < arq_size) {
        fprintf(stderr, "[!] Arquivo '%s' não pôde ser totalmente lido\n", path);
    }
    buffer[n] = '\0'; // terminando com 0 manualmente
    fclose(arq);
    return buffer;
}

int main(int argc, char *argv[]) {
    const char *filename = "entrada.rasc";
    if(argc > 1) filename = argv[1];

    char *source = read_file(filename);
    section("Tokens e diagnósticos léxicos");
    tokenize(source, filename); // para testes do scanner
    section("\nÁrvore sintática abstrata");

    ParseState parse;
    StringRepo strings;
    DiagnosticVec diagnostics;
    string_repo_init(&strings);
    diagnostic_vec_init(&diagnostics);
    parse_init(&parse, &strings, &diagnostics);

    Expr *ast = parse_prog(&parse, source);
    expr_pretty_print(ast);
    parse_free(&parse);

    diagnostics_pretty_print(&diagnostics, filename, source);
    diagnostic_vec_free(&diagnostics);
    string_repo_free(&strings);
    free(source);
    return 0;
}
