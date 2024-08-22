#include <fmt/core.h>

#include "table.h"
#include "parser.h"
#include "scanner.h"
#include "symbols.h"
#include "ast.h"

void section(const char *title) {
    fmt::print("{}\n----------------------------------\n", title);
}

int main() {
    const char *source = "seja PI real = 3.14";

    StringInterner intern;
    Scanner scan(source, intern);
    section("Tokens");
    scan.tokenize_debug();

    auto [ast, table] = parse(source);
    if(ast == nullptr) return 1;
    section("\nÁrvore sintática abstrata (AST)");
    ast_print(*ast, intern);
    puts("\n");

    section("Tabela de símbolos");
    table_print(table, intern);
}
