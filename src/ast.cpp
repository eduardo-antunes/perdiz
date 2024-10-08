#include "op.h"
#include "ast.h"

#include <fmt/core.h>
using fmt::print;

// Visitante para impressão legível da AST
class AST_printer : public AST_visitor {
    int level_ = 0;          // nível de aninhamento atual
    bool first_ = true;      // indica se a instrução atual é a primeira da AST
    bool new_level_ = false; // diz se o nível atual acabou de se iniciar

    // Métodos auxiliares ----------------------------------

    // Imprime o necessário para encaixar o nó sendo visitado no nível de
    // aninhamento atual, sendo cada nível indicado por uma quebra de linha
    // inicial e uma certa quantidade de indentação. Chamado em métodos que
    // correspondem a instruções ou 'expressões compostas'
    void print_nesting() {
        if(new_level_) {
            print("\n");
            new_level_ = false;
        }
        for(int i = 0; i < level_; ++i)
            print("  ");
    }

    // Começa ou termina um nível de aninhamento
    void start_nesting() { ++level_; new_level_ = true; }
    void end_nesting()   { --level_; new_level_ = false; }

    // Instruções ------------------------------------------

    void visit(const Enquanto &node) override {
        print_nesting();
        print("(enquanto ");

        start_nesting();
        node.condition->accept(*this);
        node.body->accept(*this);
        end_nesting();
        print(")");
    }

    void visit(const Block &node) override {
        print_nesting();
        for(auto &stmt : node.statements) {
            if(!first_) print("\n");
            else first_ = false;
            stmt->accept(*this);
        }
    }

    void visit(const SejaDecl &node) override {
        print_nesting();
        print("(seja ${} ", node.sym);

        start_nesting();
        node.init_expr->accept(*this);
        end_nesting();
        print(")");
    }

    void visit(const Atrib &node) override {
        print_nesting();
        print("(atrib ${} ", node.sym);

        start_nesting();
        node.expr->accept(*this);
        end_nesting();
        print(")");
    }

    // Expressões primárias --------------------------------

    void visit(const SymExpr &node) override {
        print("${}", node.sym);
    }

    void visit(const IntExpr &node) override {
        print("{}", node.num);
    }

    void visit(const RealExpr &node) override {
        print("{}", node.num);
    }

    void visit(const LogExpr &node) override {
        print("{}", node.val ? "verdadeiro" : "falso");
    }

    // Expressões compostas --------------------------------

    void visit(const UnaryExpr &node) override {
        print_nesting();
        print("({} ", unary_text[node.op]);

        start_nesting();
        node.rhs->accept(*this);
        end_nesting();
        print(")");
    }

    void visit(const BinExpr &node) override {
        print_nesting();
        print("({} ", operator_text[node.op]);

        start_nesting();
        node.lhs->accept(*this);
        print(" ");
        node.rhs->accept(*this);
        end_nesting();
        print(")");
    }
};

// Impressão legível da AST
void ast_print(const AST_node &node) {
    AST_printer p;
    node.accept(p);
    print("\n");
}
