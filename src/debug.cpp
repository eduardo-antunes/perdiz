#include "op.h"
#include "str.h"
#include "ast.h"
#include "debug.h"
#include "scanner.h"
#include "tokens.h"
#include "diagnostics.h"

#include <string_view>
using std::string_view;

#include <fmt/core.h>
using fmt::print;

// Produz e imprime os tokens correspondentes a um código
void tokenize(const char *source_code) {
    int prev_line = -1;
    bool first_line = true;
    String_repo strings;
    Scanner scan(source_code, strings);
    while(true) {
        Token tok = scan.get_token();
        if(tok.tipo == TOK_END) break;

        Loc loc = tok.loc;
        if(loc.line > prev_line) {
            prev_line = loc.line;
            if(!first_line) print("\n");
            else first_line = false;
            print("--> Na linha {}:\n", loc.line);
        }
        int length = loc.end_col - loc.col;
        print("  {:02d} - {:02d}: {} ", loc.col, length, token_text[tok.tipo]);
        switch(tok.tipo) {
            case TOK_INTEIRO:
                print("{}", scan.last_int());
                break;
            case TOK_REAL:
                print("{:g}", scan.last_real());
                break;
            case TOK_LOGICO:
                print("{}", scan.last_bool() ?
                        "verdadeiro" : "falso");
                break;
            case TOK_TEXTO:
                print("{:?}", strings.show(scan.last_texto()));
                break;
            default:
                print("{}", scan.peek_text());
                break;
        }
        print("\n");
    }
    // Erros léxicos
    int erros = 0, avisos = 0;
    while(true) {
        auto diag = scan.diag();
        if(diag == nullptr) break;
        switch(diag->kind()) {
            case DIAG_ERROR: ++erros; break;
            case DIAG_WARNING: ++avisos; break;
            case DIAG_HINT: break;
        }
        diag->display("entrada.ras");
    }
    print("{} erros, {} avisos\n", erros, avisos);
}

// Visitante para impressão legível da AST
class AST_printer : public AST_visitor {
public:
    AST_printer(const String_repo &strings): strings_(strings) {}

private:
    int level_ = 0;          // nível de aninhamento atual
    bool first_ = true;      // indica se a instrução atual é a primeira da AST
    bool new_level_ = false; // diz se o nível atual acabou de se iniciar
    const String_repo &strings_;

    // Métodos auxiliares ------------------------------------------------------

    // Imprime o necessário para encaixar o nó sendo visitado no nível de
    // aninhamento atual, sendo cada nível indicado por uma quebra de linha
    // inicial e uma certa quantidade de indentação. Chamado em métodos que
    // correspondem a instruções ou 'expressões compostas'
    void print_nesting(string_view name = "") {
        if(new_level_) {
            print("\n");
            new_level_ = false;
        }
        for(int i = 0; i < level_; ++i)
            print("  ");
        if(name != "") print("({} ", name);
    }

    // Começa ou termina um nível de aninhamento
    void start_nesting() { ++level_; new_level_ = true; }
    void end_nesting()   { --level_; new_level_ = false; }

    // Imprime com indentação apropriada (caso necessário)
    void print_ind(string_view title = "") {
        if(title == "") {
            print("\n");
            return;
        }
        print("\n");
        for(int i = 0; i < level_; ++i)
            print("  ");
        print(":{}\n", title);
    }

    // Instruções --------------------------------------------------------------

    void visit(const Enquanto &node) override {
        print_nesting("enquanto");

        start_nesting();
        node.condition->accept(*this);
        print_ind();
        node.body->accept(*this);
        end_nesting();
        print(")");
    }

    void visit(const Se &node) override {
        print_nesting("se");

        start_nesting();
        node.condition->accept(*this);
        print_ind("caso-verdadeiro");
        node.body->accept(*this);
        if(node.else_body != nullptr) {
            print_ind("caso-falso");
            node.else_body->accept(*this);
        }
        end_nesting();
        print(")");
    }

    void visit(const Caso &node) override {
        bool padrao = (node.condition == nullptr);
        print_nesting(padrao ? "padrão" : "caso");

        start_nesting();
        if(!padrao) {
            node.condition->accept(*this);
            print_ind();
        }
        if(node.body != nullptr)
            node.body->accept(*this);
        end_nesting();
        print(")");
    }

    void visit(const Escolha &node) override {
        print_nesting("escolha");
        if(node.control != NO_SYMBOL)
            print("${}", node.control);

        start_nesting();
        bool f = true;
        for(auto &caso : node.casos) {
            if(!f) print("\n");
            else f = false;
            caso->accept(*this);
        }
        end_nesting();
        print(")");
    }

    void visit(const Block &node) override {
        print_nesting();
        bool not_first = false;
        if(!first_) {
            not_first = true;
            print("(faça ");
            start_nesting();
        } else first_ = false;

        bool f = true;
        for(auto &stmt : node.statements) {
            if(!f) print("\n");
            else f = false;
            stmt->accept(*this);
        }
        if(not_first) {
            end_nesting();
            print(")");
        }
    }

    void visit(const Seja_decl &node) override {
        print_nesting("seja");
        print("${} ", node.sym);

        start_nesting();
        node.init_expr->accept(*this);
        end_nesting();
        print(")");
    }

    void visit(const Atrib &node) override {
        print_nesting("atrib");
        print("${} ", node.sym);

        start_nesting();
        node.expr->accept(*this);
        end_nesting();
        print(")");
    }

    // Expressões primárias --------------------------------

    void visit(const Sym_expr &node) override {
        print("${}", node.sym);
    }

    void visit(const Int_expr &node) override {
        print("{}", node.num);
    }

    void visit(const Real_expr &node) override {
        print("{}", node.num);
    }

    void visit(const Log_expr &node) override {
        print("{}", node.val ? "verdadeiro" : "falso");
    }

    void visit(const Str_expr &node) override {
        print("\"{}\"", strings_.show(node.texto));
    }

    // Expressões compostas --------------------------------

    void visit(const Unary_expr &node) override {
        print_nesting();
        print("({} ", unary_text[node.op]);

        start_nesting();
        node.rhs->accept(*this);
        end_nesting();
        print(")");
    }

    void visit(const Bin_expr &node) override {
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

// Adotando o formato da linguagem lisp, imprime uma árvore sintática
void lisp_print_ast(const AST_node &ast, const String_repo &strings) {
    AST_printer printer {strings};
    ast.accept(printer);
    print("\n");
}
