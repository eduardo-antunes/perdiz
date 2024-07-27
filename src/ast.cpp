#include <cstdio>
#include "ast.h"

// Imprime uma quantidade de tabs/espaços condizente com o nível de indentação
void Printer::print_indent() const {
    for(int i = 0; i < indent_level; ++i)
        printf("  ");
}

void Printer::visit(IntExpr &node) {
    printf("%d", node.integral);
}

void Printer::visit(RealExpr &node) {
    printf("%g", node.real);
}

void Printer::visit(LogExpr &node) {
    const char *text = node.logic ? "verdadeiro" : "falso";
    printf("%s", text);
}

void Printer::visit(UnaryExpr &node) {
    if(indent_level != 0) printf("\n");
    print_indent();
    printf("(%s ", unary_text[node.op]);
    ++indent_level;
    node.rhs->accept(*this);
    --indent_level;
    printf(")");
}

void Printer::visit(BinExpr &node) {
    if(indent_level != 0) printf("\n");
    print_indent();
    printf("(%s ", operator_text[node.op]);
    ++indent_level;
    node.lhs->accept(*this);
    node.rhs->accept(*this);
    --indent_level;
    printf(")");
}
