#include <cstdio>
#include <memory>
#include "scanner.h"
#include "ast.h"

int main() {
    const char *source = "seja precisão = 3.1_4";
    Scanner scan(source);
    scan.tokenize_all();
    printf("\n");

    using namespace std;
    auto num1 = make_unique<IntExpr>(5);
    auto num2 = make_unique<IntExpr>(4);
    auto num3 = make_unique<IntExpr>(3);

    auto i0 = make_unique<UnaryExpr>(UNOP_MINUS, std::move(num1));
    auto i1 = make_unique<BinExpr>(OP_LESS_EQ, std::move(num2), std::move(i0));
    auto i2 = make_unique<BinExpr>(OP_CONJ, std::move(num3), std::move(i1));

    Printer p;
    i2->accept(p);
    printf("\n");
    return 0;
}
