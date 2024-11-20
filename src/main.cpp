#include "debug.h"
#include "parser.h"
#include "diagnostics/core.h"

#include <algorithm>
#include <cstdio>
#include <fmt/core.h>
#include <memory>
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
    const char *filename = "entrada.ras";
    const char *source = read_file(filename);
    section("Tokens");
    tokenize(source);

    Diagnostics diags;
    Parser parser(source, diags);
    auto ast = parser.parse_program();
    if(ast != nullptr) {
        section("\nÁrvore sintática");
        lisp_print_ast(*ast, *parser.strings_);
    }
    section("\nTabela de símbolos");
    parser.table_->print(*parser.strings_, *parser.tipos_);


    section("\nDiagnósticos");
    std::sort(diags.begin(), diags.end()); // ordena por localização

    Diag_context ctx = { .strings = &*parser.strings_,
        .tipos = &*parser.tipos_ };
    display_diagnostics(diags, filename, source, ctx);

    delete[] source;
    return 0;
}
