#include "ast.h"
#include "table.h"
#include <fmt/format.h>

using fmt::print;

// Visitante para impressão legível da AST
struct AST_printer : public AST_visitor {
    SymTable table_;
    int indent_level_;

    AST_printer(const SymTable &table)
        : table_(table), indent_level_(0) {}

    // Imprime espaços para expressar o nível atual de indentação
    void print_indent() const {
        if(indent_level_ != 0) print("\n");
        for(int i = 0; i < indent_level_; ++i)
            print("    ");
    }

    void visit(Program &node) {
        for(auto &stmt : node.statements) {
            stmt->accept(*this);
            print("\n");
        }
    }

    void visit(SejaDecl &node) {
        print_indent();
        auto id = table_.name(node.identifier_);
        print("(seja {} :igual-a ", id);
        ++indent_level_;
        node.init_expr_->accept(*this);
        --indent_level_;
        print(")");
    }

    void visit(Atrib &node) {
        print_indent();
        auto id = table_.name(node.identifier_);
        print("(atribui {} :igual-a ", id);
        ++indent_level_;
        node.expr_->accept(*this);
        --indent_level_;
        print(")");
    }

    void visit(SymExpr &node) {
        print("{}", table_.name(node.identifier));
    }

    void visit(IntExpr &node) {
        print("{}", node.val_);
    }

    void visit(RealExpr &node) {
        print("{:g}", node.val_);
    }

    void visit(LogExpr &node) {
        const char *text = node.val_ ? "verdadeiro" : "falso";
        print("{}", text);
    }

    void visit(UnaryExpr &node) {
        print_indent();
        print("({} ", unary_text[node.op_]);

        ++indent_level_;
        node.rhs_->accept(*this);
        --indent_level_;
        print(")");
    }

    void visit(BinExpr &node) {
        print_indent();
        print("({} ", operator_text[node.op_]);

        ++indent_level_;
        node.lhs_->accept(*this);
        print(" ");
        node.rhs_->accept(*this);
        --indent_level_;
        print(")");
    }
};

// Impressão legível da AST
void ast_print(AST_node &node, const SymTable &table) {
    AST_printer p(table);
    node.accept(p);
}
