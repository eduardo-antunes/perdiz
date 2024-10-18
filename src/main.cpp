#include "ast.h"
#include "parser.h"
#include "scanner.h"
#include "str.h"
#include "symbols.h"

#include <cstdio>
#include <fmt/core.h>
using fmt::print;

// Bom e velho método C para ler o arquivo em uma string
static char *read_file(const char *path) {
    FILE *arq = fopen(path, "rb");
    if(arq == NULL) {
        print(stderr, "[!] Arquivo '{}' não pôde ser aberto\n", path);
        exit(74);
    }
    fseek(arq, 0, SEEK_END);
    size_t arq_size = ftell(arq);
    rewind(arq);

    char *buffer = new char[arq_size + 1];
    size_t n = fread(buffer, sizeof(char), arq_size, arq);
    if(n < arq_size) {
        print(stderr, "[!] Arquivo '{}' não pôde ser totalmente lido\n", path);
    }
    buffer[n] = '\0'; // terminando com 0 manualmente
    fclose(arq);
    return buffer;
}

static inline void section(const char *title) {
    print("{}\n----------------------------------\n", title);
}

int main() {
    String_repo repo;
    const char *source = read_file("entrada.ras");

    Scanner scan(source, repo);
    section("Tokens");
    scan.tokenize_debug();

    auto [ast, table, names] = parse(source);
    if(ast != nullptr) {
        section("\nÁrvore sintática abstrata (AST)");
        ast_print(*ast, *names);
    }
    if(table->size() != 0) {
        section("\nTabela de símbolos");
        table_print(*table, *names);
    }
    delete[] source;
    return 0;
}
