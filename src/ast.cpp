#include <cstdio>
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
        if(indent_level_ != 0) printf("\n");
        for(int i = 0; i < indent_level_; ++i)
            printf("    ");
    }

    void visit(SejaDecl &node) {
        print_indent();
        auto id = intern_.get_string(node.id_sym_);
        printf("(seja %s :igual-a ", id.data());
        ++indent_level_;
        node.init_expr_->accept(*this);
        --indent_level_;
        printf(")");
    }

    void visit(SymbolExpr &node) {
        printf("%s", intern_.get_string(node.id_sym_).data());
    }

    void visit(IntExpr &node) {
        printf("%d", node.val_);
    }

    void visit(RealExpr &node) {
        printf("%g", node.val_);
    }

    void visit(LogExpr &node) {
        const char *text = node.val_ ? "verdadeiro" : "falso";
        printf("%s", text);
    }

    void visit(UnaryExpr &node) {
        print_indent();
        printf("(%s ", unary_text[node.op_]);

        ++indent_level_;
        node.rhs_->accept(*this);
        --indent_level_;
        printf(")");
    }

    void visit(BinExpr &node) {
        print_indent();
        printf("(%s ", operator_text[node.op_]);

        ++indent_level_;
        node.lhs_->accept(*this);
        printf(" ");
        node.rhs_->accept(*this);
        --indent_level_;
        printf(")");
    }
};

// Impressão legível da AST
void ast_print(AST_node &node, const StringInterner &intern) {
    AST_printer p(intern);
    node.accept(p);
}
