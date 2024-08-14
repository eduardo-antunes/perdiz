#include <cstdio>
#include "ast.h"
#include "symbols.h"

// Visitante para impressão legível da AST
struct AST_printer : public AST_visitor {
    StringInterner identifiers;
    int indent_level;

    AST_printer(const StringInterner &identifiers)
        : identifiers(identifiers), indent_level(0) {}

    // Imprime espaços para expressar o nível atual de indentação
    void print_indent() const {
        if(indent_level != 0) printf("\n");
        for(int i = 0; i < indent_level; ++i)
            printf("    ");
    }

    void visit(SejaDecl &node) {
        print_indent();
        auto id = identifiers.get_string(node.identifier_sym);
        printf("(seja %s :igual-a", id.data());
        ++indent_level;
        node.initializer_expr->accept(*this);
        --indent_level;
    }

    void visit(SymbolExpr &node) {
        printf("%s", identifiers.get_string(node.sym).data());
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
        print_indent();
        printf("(%s ", unary_text[node.op]);

        ++indent_level;
        node.rhs->accept(*this);
        --indent_level;
        printf(")");
    }

    void visit(BinExpr &node) {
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
void ast_print(AST_node &node, const StringInterner &identifiers) {
    AST_printer p(identifiers);
    node.accept(p);
}
