#include <fmt/core.h>
#include "ast.h"
#include "symbols.h"

// Visitante para impressão legível da AST
struct AST_printer : public AST_visitor {
    StringInterner intern_;
    int indent_level_;

    AST_printer(const StringInterner &intern)
        : intern_(intern), indent_level_(0) {}

    // Imprime espaços para expressar o nível atual de indentação
    void print_indent() const {
        if(indent_level_ != 0) fmt::print("\n");
        for(int i = 0; i < indent_level_; ++i)
            fmt::print("    ");
    }

    void visit(SejaDecl &node) {
        print_indent();
        auto id = intern_.get_string(node.id_sym_);
        fmt::print("(seja {} :igual-a ", id);
        ++indent_level_;
        node.init_expr_->accept(*this);
        --indent_level_;
        fmt::print(")");
    }

    void visit(SymbolExpr &node) {
        fmt::print("{}", intern_.get_string(node.id_sym_));
    }

    void visit(IntExpr &node) {
        fmt::print("{}", node.val_);
    }

    void visit(RealExpr &node) {
        fmt::print("{:g}", node.val_);
    }

    void visit(LogExpr &node) {
        const char *text = node.val_ ? "verdadeiro" : "falso";
        fmt::print("{}", text);
    }

    void visit(UnaryExpr &node) {
        print_indent();
        fmt::print("({} ", unary_text[node.op_]);

        ++indent_level_;
        node.rhs_->accept(*this);
        --indent_level_;
        fmt::print(")");
    }

    void visit(BinExpr &node) {
        print_indent();
        fmt::print("({} ", operator_text[node.op_]);

        ++indent_level_;
        node.lhs_->accept(*this);
        fmt::print(" ");
        node.rhs_->accept(*this);
        --indent_level_;
        fmt::print(")");
    }
};

// Impressão legível da AST
void ast_print(AST_node &node, const StringInterner &intern) {
    AST_printer p(intern);
    node.accept(p);
}
