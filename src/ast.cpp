#include "ast.h"
#include <fmt/format.h>

using fmt::print;

// Visitante para impressão legível da AST
class AST_printer : public AST_visitor {
    int indent_level_{0};

    // Imprime espaços para expressar o nível atual de indentação
    void print_indent() const {
        if(indent_level_ != 0) print("\n");
        for(int i = 0; i < indent_level_; ++i)
            print("    ");
    }

    void visit(Enquanto &node) {
        print("(enquanto ");
        node.condition->accept(*this);
        ++indent_level_;
        node.body->accept(*this);
        --indent_level_;
        print(")");
    }

    void visit(Block &node) {
        bool first = true;
        for(auto &stmt : node.statements) {
            if(!first) print("\n");
            else first = false;
            stmt->accept(*this);
        }
    }

    void visit(SejaDecl &node) {
        print_indent();
        print("(seja ${} :igual-a ", node.sym);
        ++indent_level_;
        node.init_expr->accept(*this);
        --indent_level_;
        print(")");
    }

    void visit(Atrib &node) {
        print_indent();
        print("(atribui ${} ", node.sym);
        ++indent_level_;
        node.expr->accept(*this);
        --indent_level_;
        print(")");
    }

    void visit(SymExpr &node) {
        print("${}", node.sym);
    }

    void visit(IntExpr &node) {
        print("{}", node.val);
    }

    void visit(RealExpr &node) {
        print("{:g}", node.val);
    }

    void visit(LogExpr &node) {
        const char *text = node.val ? "verdadeiro" : "falso";
        print("{}", text);
    }

    void visit(UnaryExpr &node) {
        print_indent();
        print("({} ", unary_text[node.op]);

        ++indent_level_;
        node.rhs->accept(*this);
        --indent_level_;
        print(")");
    }

    void visit(BinExpr &node) {
        print_indent();
        print("({} ", operator_text[node.op]);

        ++indent_level_;
        node.lhs->accept(*this);
        print(" ");
        node.rhs->accept(*this);
        --indent_level_;
        print(")");
    }
};

// Impressão legível da AST
void ast_print(AST_node &node) {
    AST_printer p;
    node.accept(p);
    print("\n");
}
