#include "op.h"
#include "str.h"
#include "ast.h"
#include "debug.h"
#include "scanner.h"
#include "symbols.h"
#include "tokens.h"

#include <string_view>
using std::string_view;

#include <fmt/core.h>
using fmt::print;

// Jesus cristo, o código nesse módulo tem se tornado cada vez mais horroroso
// TODO URGENTE: refatorar esse trem, tá mais feio que um cão chupando manga

// Produz e imprime os tokens correspondentes a um código
void tokenize(const char *source_code) {
    int prev_line = -1;
    bool first_line = true;

    String_repo strings;
    Diagnostics diags;
    Scanner scan(source_code, strings, diags);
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
        print("  {:02d} - {:02d}: {} ", loc.col, loc.length,
                token_debug_text[tok.tipo]);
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
                if(scan.last_texto() == NO_STR) print("<literal-inválido>");
                else print("{:?}", strings.show(scan.last_texto()));
                break;
            default:
                print("{}", scan.peek_text());
                break;
        }
        print("\n");
    }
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

    void visit(const Enquanto &enquanto) override {
        print_nesting("enquanto");

        start_nesting();
        enquanto.condition->accept(*this);
        print_ind();
        enquanto.body->accept(*this);
        end_nesting();
        print(")");
    }

    void visit(const ParaRegular &para) override {
        print_nesting("para");
        print(":variável-controle ${}", para.control);

        start_nesting();
        para.init_expr->accept(*this);
        end_nesting();

        start_nesting();
        para.condition->accept(*this);
        end_nesting();

        start_nesting();
        para.post->accept(*this);
        end_nesting();

        start_nesting();
        para.body->accept(*this);
        end_nesting();
    }

    void visit(const ParaPascal &para) override {
        print_nesting("para-pascal");
        print(":variável-controle ${}", para.control);

        start_nesting();
        para.start->accept(*this);
        end_nesting();

        start_nesting();
        para.stop->accept(*this);
        end_nesting();

        start_nesting();
        para.step->accept(*this);
        end_nesting();

        start_nesting();
        para.body->accept(*this);
        end_nesting();
    }

    void visit(const Se &se) override {
        print_nesting("se");

        start_nesting();
        se.condition->accept(*this);
        print_ind("caso-verdadeiro");
        se.body->accept(*this);
        if(se.else_body != nullptr) {
            print_ind("caso-falso");
            se.else_body->accept(*this);
        }
        end_nesting();
        print(")");
    }

    void visit(const Caso &caso) override {
        bool padrao = (caso.condition == nullptr);
        print_nesting(padrao ? "padrão" : "caso");

        if(!padrao) {
            start_nesting();
            caso.condition->accept(*this);
            end_nesting();
        }
        if(caso.body != nullptr) {
            start_nesting();
            caso.body->accept(*this);
            end_nesting();
        }
        print(")");
    }

    void visit(const Escolha &escolha) override {
        print_nesting("escolha");
        if(escolha.control != NO_SYMBOL)
            print("${}", escolha.control);

        start_nesting();
        bool f = true;
        for(auto &caso : escolha.casos) {
            if(!f) print("\n");
            else f = false;
            caso->accept(*this);
        }
        end_nesting();
        print(")");
    }

    void visit(const Block &block) override {
        print_nesting();
        bool not_first = false;
        if(!first_) {
            not_first = true;
            print("(faça ");
            start_nesting();
        } else first_ = false;

        if(block.statements.size() > 0) {
            bool f = true;
            for(auto &stmt : block.statements) {
                if(!f) print("\n");
                else f = false;
                stmt->accept(*this);
            }
        } else print(":nada"); // indicação de bloco vazio
        if(not_first) {
            end_nesting();
            print(")");
        }
    }

    void visit(const Seja_decl &seja) override {
        print_nesting("seja");
        print("${} ", seja.sym);

        start_nesting();
        seja.init_expr->accept(*this);
        end_nesting();
        print(")");
    }

    void visit(const Atrib &atrib) override {
        print_nesting("atrib");
        print("${} ", atrib.sym);

        start_nesting();
        atrib.expr->accept(*this);
        end_nesting();
        print(")");
    }

    // Expressões primárias --------------------------------

    void visit(const Sym_expr &node) override {
        if(new_level_) print(" ");
        if(node.sym != NO_SYMBOL) print("${}", node.sym);
        else print("$_");
    }

    void visit(const Int_expr &node) override {
        if(new_level_) print(" ");
        print("{}", node.num);
    }

    void visit(const Real_expr &node) override {
        if(new_level_) print(" ");
        print("{}", node.num);
    }

    void visit(const Log_expr &node) override {
        if(new_level_) print(" ");
        print("{}", node.val ? "verdadeiro" : "falso");
    }

    void visit(const Text_expr &node) override {
        if(new_level_) print(" ");
        if(node.texto == NO_STR) print("\'literal-inválido");
        else print("{:?}", strings_.show(node.texto));
    }

    void visit(const Vec_expr &vec) override {
        if(new_level_) print(" ");
        bool first = true;
        print("[");
        for(auto &item : vec.items) {
            if(!first) print(", ");
            else first = false;
            item->accept(*this);
        }
        print("]");
    }

    // Expressões compostas --------------------------------

    void visit(const Unary_expr &node) override {
        print_nesting();
        print("({}", unary_text[node.op]);

        start_nesting();
        node.rhs->accept(*this);
        end_nesting();
        print(")");
    }

    void visit(const Bin_expr &node) override {
        print_nesting();
        print("({}", operator_text[node.op]);

        start_nesting();
        node.lhs->accept(*this);
        end_nesting();

        start_nesting();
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
