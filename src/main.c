#include <stdio.h>
#include <stdlib.h>

#include "ast/expr.h"
#include "ast/expr_utils.h"
#include "ast/pretty_printer.h"

#include "debug.h"
#include "diagnostics.h"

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

    const char *source = read_file(filename);
    DiagContext context = {
        .log = stdout,
        .filename = filename,
    };

    section("Tokens e diagnósticos léxicos");
    tokenize(source, &context); // para testes do scanner
    section("\nÁrvore sintática abstrata");

    Expr *e1 = expr_unaria_new(UNOP_menos, expr_inteiro_new(5));
    Expr *e2 = expr_real_new(3.14159);
    Expr *e3 = expr_binaria_new( e1, BINOP_menor_igual, e2);
    expr_pretty_print(e3);
    expr_free(e3);
    return 0;
}
