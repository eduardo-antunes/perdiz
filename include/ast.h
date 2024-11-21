#ifndef RASCUNHO_AST_H
#define RASCUNHO_AST_H

#include <memory>
#include <vector>

#include "op.h"
#include "str.h"
#include "symbols.h"

// Define a representação de árvore sintática abstrata (AST) para o código

// O padrão "Visitor" ou visitante permite desacoplar as classes da AST dos
// sistemas que operam sobre elas. Em um estilo OO tradicional, esses sistemas
// poderiam ser métodos nas próprias classes, mas isso é muito bagunçado; coisas
// como geração de código ficariam embarcadas na AST. Esse padrão retifica isso.

struct Enquanto;
struct ParaRegular;
struct ParaPascal;
struct Se;
struct Caso;
struct Escolha;
struct Block;
struct Seja_decl;
struct Atrib;

struct Sym_expr;
struct Int_expr;
struct Real_expr;
struct Log_expr;
struct Text_expr;
struct Vec_expr;
struct Unary_expr;
struct Bin_expr;

// Visitante abstrato da AST
struct AST_visitor {
    virtual ~AST_visitor() = default;
    virtual void visit(const Enquanto &node)    = 0;
    virtual void visit(const ParaRegular &node) = 0;
    virtual void visit(const ParaPascal &node)  = 0;
    virtual void visit(const Se &node)          = 0;
    virtual void visit(const Caso &node)        = 0;
    virtual void visit(const Escolha &node)     = 0;
    virtual void visit(const Block &node)       = 0;
    virtual void visit(const Seja_decl &node)   = 0;
    virtual void visit(const Atrib &node)       = 0;

    virtual void visit(const Sym_expr &node)   = 0;
    virtual void visit(const Int_expr &node)   = 0;
    virtual void visit(const Real_expr &node)  = 0;
    virtual void visit(const Log_expr &node)   = 0;
    virtual void visit(const Text_expr &node)  = 0;
    virtual void visit(const Vec_expr &node)  = 0;
    virtual void visit(const Unary_expr &node) = 0;
    virtual void visit(const Bin_expr &node)   = 0;
};

// Nó genérico da AST
struct AST_node {
    virtual ~AST_node() = default;
    virtual void accept(AST_visitor &v) const = 0;
};

struct Stmt : AST_node {}; // instrução genérica
struct Expr : AST_node {}; // expressão genérica

// Estrutura de repetição enquanto
struct Enquanto : Stmt {
    std::unique_ptr<Expr> condition;
    std::unique_ptr<Block> body;

    Enquanto(std::unique_ptr<Expr> condition, std::unique_ptr<Block> body)
        : condition(std::move(condition)), body(std::move(body)) {}

    void accept(AST_visitor &v) const override { v.visit(*this); }
};

// Estrutura de repetição para estilo C ("regular")
struct ParaRegular : Stmt {
    Symbol_id control; // variável de controle
    std::unique_ptr<Expr> init_expr; // expressão inicializadora
    std::unique_ptr<Expr> condition; // condição
    std::unique_ptr<Stmt> post;      // pós-instrução (atribuição ou chamada)
    std::unique_ptr<Block> body;

    // Construtor monstruoso; talvez fosse possível aplicar o padrão builder
    ParaRegular(Symbol_id control, std::unique_ptr<Expr> init_expr,
            std::unique_ptr<Expr> condition, std::unique_ptr<Stmt> post,
            std::unique_ptr<Block> body)
        : control(control), init_expr(std::move(init_expr))
        , condition(std::move(condition)), post(std::move(post))
        , body(std::move(body)) {}

    void accept(AST_visitor &v) const override { v.visit(*this); }
};

// Estrutura de repetição para estilo Pascal
struct ParaPascal : Stmt {
    Symbol_id control; // variável de controle
    std::unique_ptr<Expr> start; // valor inicial
    std::unique_ptr<Expr> stop;  // valor final (inclusive)
    std::unique_ptr<Expr> step;  // passo
    std::unique_ptr<Block> body;

    // Construtor monstruoso; talvez fosse possível aplicar o padrão builder
    ParaPascal(Symbol_id control, std::unique_ptr<Expr> start,
            std::unique_ptr<Expr> stop,
            std::unique_ptr<Expr> step,
            std::unique_ptr<Block> body)
        : control(control), start(std::move(start))
        , stop(std::move(stop)), step(std::move(step))
        , body(std::move(body)) {}

    void accept(AST_visitor &v) const override { v.visit(*this); }
};

// Estrutura condicional se-senão
struct Se : Stmt {
    std::unique_ptr<Expr> condition;
    std::unique_ptr<Block> body;

    // NOTA o atributo else_body pode ser nulo, caso o 'se' não possua uma
    // cláusula 'senão'. Isso é uma situação bastante comum
    std::unique_ptr<Stmt> else_body;

    Se(std::unique_ptr<Expr> condition, std::unique_ptr<Block> body,
            std::unique_ptr<Stmt> not_body = nullptr)
        : condition(std::move(condition)), body(std::move(body)),
        else_body(std::move(not_body)) {}

    void accept(AST_visitor &v) const override { v.visit(*this); }
};

// Caso individual em escolha-caso
struct Caso : Stmt {
    // A condição pode ser um valor ao qual a variável de controle pode ser
    // comparada ou uma expressão qualquer do tipo lógico. Pode também ser
    // nula, o que indica um caso padrão
    std::unique_ptr<Expr> condition;

    // O bloco pode ser nulo, o que indica um caso vazio com comportamento de
    // fallthrough. A lógica é parecida com a do case do C#
    std::unique_ptr<Block> body;

    Caso(std::unique_ptr<Expr> condition, std::unique_ptr<Block> body)
        : condition(std::move(condition)), body(std::move(body)) {}

    void accept(AST_visitor &v) const override { v.visit(*this); }
};

// Estrutura condicional escolha-caso
struct Escolha : Stmt {
    // A variável de controle pode estar ausente, o que indica que a estrutura
    // está sendo usada como uma cadeia se-senão, como em Golang
    Symbol_id control;
    std::vector<std::unique_ptr<Caso>> casos;

    Escolha(Symbol_id control, std::vector<std::unique_ptr<Caso>> casos)
        : control(control), casos(std::move(casos)) {}

    void accept(AST_visitor &v) const override { v.visit(*this); }
};

// Bloco de instruções
struct Block : Stmt {
    std::vector<std::unique_ptr<Stmt>> statements;

    Block(std::vector<std::unique_ptr<Stmt>> &&stmts)
        : statements(std::move(stmts)) {}

    void accept(AST_visitor &v) const override { v.visit(*this); }
};

// Declaração de variável ou constante ('seja')
struct Seja_decl : Stmt {
    Symbol_id sym;
    std::unique_ptr<Expr> init_expr;

    Seja_decl(Symbol_id id, std::unique_ptr<Expr> init_expr)
        : sym(id), init_expr(std::move(init_expr)) {}

    void accept(AST_visitor &v) const override { v.visit(*this); }
};

// Atribuição de variável
struct Atrib : Stmt {
    Symbol_id sym;
    std::unique_ptr<Expr> expr;

    Atrib(Symbol_id id, std::unique_ptr<Expr> expr)
        : sym(id), expr(std::move(expr)) {}

    void accept(AST_visitor &v) const override { v.visit(*this); }
};

// Acesso a variável ou constante
struct Sym_expr : Expr {
    Symbol_id sym;
    Sym_expr(Symbol_id sym): sym(sym) {}
    void accept(AST_visitor &v) const override { v.visit(*this); }
};

// Inteiros literais
struct Int_expr : Expr {
    int num;
    Int_expr(int num): num(num) {}
    void accept(AST_visitor &v) const override { v.visit(*this); }
};

// Reais literais
struct Real_expr : Expr {
    double num;
    Real_expr(double num): num(num) {}
    void accept(AST_visitor &v) const override { v.visit(*this); }
};

// Lógicos literais (verdadeiro e falso)
struct Log_expr : Expr {
    bool val;
    Log_expr(bool val): val(val) {}
    void accept(AST_visitor &v) const override { v.visit(*this); }
};

// Strings literais. O objeto de string não está diretamente contido em nós
// desse tipo; em vez disso, o ID da string internalizada é utilizado.
struct Text_expr : Expr {
    Str texto;
    Text_expr(Str texto): texto(texto) {}
    void accept(AST_visitor &v) const override { v.visit(*this); }
};

// Literais vetoriais
struct Vec_expr : Expr {
    std::vector<std::unique_ptr<Expr>> items;
    Vec_expr(std::vector<std::unique_ptr<Expr>> items)
        : items(std::move(items)) {}
    void accept(AST_visitor &v) const override { v.visit(*this); }
};

// Expressão unária; negação aritmética e lógica apenas
struct Unary_expr : Expr {
    UnaryOp op;
    std::unique_ptr<Expr> rhs;

    Unary_expr(UnaryOp op, std::unique_ptr<Expr> rhs)
        : op(op), rhs(std::move(rhs)) {}

    void accept(AST_visitor &v) const override { v.visit(*this); }
};

// Expressão binária; todos os operadores (exceto 'não') permitidos
struct Bin_expr : Expr {
    Operator op;
    std::unique_ptr<Expr> lhs, rhs;

    Bin_expr(Operator op, std::unique_ptr<Expr> lhs, std::unique_ptr<Expr> rhs)
        : op(op), lhs(std::move(lhs)), rhs(std::move(rhs)) {}

    void accept(AST_visitor &v) const override { v.visit(*this); }
};

#endif // RASCUNHO_AST_H
