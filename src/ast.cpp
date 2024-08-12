#include <cstdio>
#include "ast.h"

// Visitante para impressão legível da AST
class AST_printer : public AST_visitor {
    int indent_level {0}; // nível de indentação

    // Imprime espaços para expressar o nível atual de indentação
    void print_indent() const {
        for(int i = 0; i < indent_level; ++i)
            printf("    ");
    }

    void visit(SymbolExpr &node) {
        printf("(símbolo %02d)", node.sym);
    }

    void visit(IntExpr &node) {
        printf("%d", node.integral);
    }

    void visit(RealExpr &node) {
        printf("%g", node.real);
    }

    void visit(LogExpr &node) {
        const char *text = node.logic ? "verdadeiro" : "falso";
        printf("%s", text);
    }

    void visit(UnaryExpr &node) {
        if(indent_level != 0) printf("\n");
        print_indent();
        printf("(%s ", unary_text[node.op]);

        ++indent_level;
        node.rhs->accept(*this);
        --indent_level;
        printf(")");
    }

    void visit(BinExpr &node) {
        if(indent_level != 0) printf("\n");
        print_indent();
        printf("(%s ", operator_text[node.op]);

        ++indent_level;
        node.lhs->accept(*this);
        printf(" ");
        node.rhs->accept(*this);
        --indent_level;
        printf(")");
    }
};

// Impressão legível da AST
void ast_print(AST_node &node) {
    AST_printer p;
    node.accept(p);
}
