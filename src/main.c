#include <stdio.h>
#include <stdlib.h>

#include "parser.h"
#include "ast/core.h"
#include "string/repo.h"
#include "sym/core.h"

#include "diag/vec.h"
#include "diag/print.h"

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
    // section("Tokens e diagnósticos léxicos");
    // tokenize(source, filename); // para testes do scanner
    section("Árvore sintática abstrata");

    ParseState    parse;
    StringRepo    strings;
    DiagVec diagnostics;
    string_repo_init(&strings);
    diag_vec_init(&diagnostics);
    parse_init(&parse, &strings, &diagnostics);

    ParseResult res = parse_prog(&parse, source);
    parse_free(&parse);

    ast_pretty_print(&res.ast);
    if(res.symbols.count > 0) {
        section("Tabela de símbolos");
        sym_table_print(&res.symbols);
    }

    if(diag_vec_size(&diagnostics) > 0) {
        section("\nDiagnósticos");
        diag_vec_print(&diagnostics, filename, source);
    }
    diag_vec_free(&diagnostics);

    parse_result_free(&res);
    free(source);
    string_repo_free(&strings);
    return 0;
}
