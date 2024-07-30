#include <cstdio>
#include <memory>
#include "parser.h"

#include "scanner.h"
#include "ast.h"

int main() {
    const char *source = "verdadeiro ou falso e 3.15 >= 2 == falso";

    Scanner scan(source);
    puts("Tokens\n----------------------------------");
    scan.tokenize_all();

    auto ast = parse(source);
    if(ast == nullptr) return 1;
    puts("\nÁrvore sintática abstrata (AST)\n----------------------------------");
    ast_print(*ast);
    printf("\n");
    return 0;
}
