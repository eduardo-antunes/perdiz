#include <fmt/core.h>

#include "ast.h"
#include "parser.h"
#include "scanner.h"

using fmt::print;

void section(const char *title) {
    print("{}\n----------------------------------\n", title);
}

int main() {
    const char *source = "seja PI real = 3.14";

    Scanner scan(source);
    section("Tokens");
    scan.tokenize_debug();

    auto [ast, table] = parse(source);
    if(ast == nullptr) return 1;
    section("\nÁrvore sintática abstrata (AST)");
    ast_print(*ast, *table);
    puts("\n");

    section("Tabela de símbolos");
    print("{}", *table);
}
