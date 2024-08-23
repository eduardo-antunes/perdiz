#include "ast.h"
#include "parser.h"
#include "scanner.h"
#include <fmt/core.h>

using fmt::print;

inline void section(const char *title) {
    print("{}\n----------------------------------\n", title);
}

int main() {
    const char *source = "seja PI real = 3.14 seja precisão inteiro = x + 5";

    Scanner scan(source);
    section("Tokens");
    scan.tokenize_debug();

    auto [ast, table] = parse(source);
    if(ast == nullptr) return 1;
    section("\nÁrvore sintática abstrata (AST)");
    ast_print(*ast, *table);

    section("\nTabela de símbolos");
    table->debug_print();
}
