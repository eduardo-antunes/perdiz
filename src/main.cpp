#include <cstdio>
#include <memory>
#include "parser.h"

#include "scanner.h"
#include "symbols.h"
#include "ast.h"

void section(const char *title) {
    printf("%s\n----------------------------------\n", title);
}

int main() {
    const char *source = "seja x = verdadeiro ou y e precisão >= (2 + precisão) / 5 == PI";
    section("Código-fonte");
    printf("%s\n\n", source);

    StringInterner intern;
    Scanner scan(source, intern);
    section("Tokens");
    scan.tokenize_all();

    auto ast = parse(source);
    if(ast == nullptr) return 1;
    section("\nÁrvore sintática abstrata (AST)");
    ast_print(*ast, intern);
    printf("\n\n");

    section("Símbolos");
    intern.pretty_print();
    return 0;
}
