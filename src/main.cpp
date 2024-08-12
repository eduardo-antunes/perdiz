#include <cstdio>
#include <iostream>
#include "symbols.h"
/*
#include <memory>
#include "parser.h"

#include "scanner.h"
#include "ast.h"
*/

int main() {
    /*
    const char *source = "verdadeiro ou falso e 3.15 >= (2 + 3) / 5 == 4";
    printf("Código-fonte\n----------------------------------\n%s\n\n", source);

    Scanner scan(source);
    puts("Tokens\n----------------------------------");
    scan.tokenize_all();

    auto ast = parse(source);
    if(ast == nullptr) return 1;
    puts("\nÁrvore sintática abstrata (AST)\n----------------------------------");
    ast_print(*ast);
    printf("\n");
    */

    StringIntern intern;
    Symbol x = intern.get_symbol("Olá");

    std::string coiso;
    printf("Símbolo %d => string %s\n", x, intern.get_string(x).data());
    std::cin >> coiso;
    Symbol y = intern.get_symbol(coiso);
    printf("Símbolo %d => string %s\n", y, intern.get_string(y).data());
    return 0;
}
