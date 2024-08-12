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
    const char *source = "verdadeiro ou x e precisão >= (2 + precisão) / 5 == PI";
    section("Código-fonte");
    printf("%s\n", source);

    StringInterner intern;
    Scanner scan(source, intern);
    section("Tokens");
    scan.tokenize_all();

    section("\nSímbolos");
    intern.pretty_print();
    printf("\n");

    auto ast = parse(source);
    if(ast == nullptr) return 1;
    section("Árvore sintática abstrata (AST)");
    ast_print(*ast);
    printf("\n\n");
    return 0;
}
