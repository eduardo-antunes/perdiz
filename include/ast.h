#ifndef RASCUNHO_AST_H
#define RASCUNHO_AST_H

#include <memory>
#include <vector>

#include "op.h"
#include "symbols.h"

// Define a representação de árvore sintática abstrata (AST) para o código

// O padrão "Visitor" ou visitante permite desacoplar as classes da AST dos
// sistemas que operam sobre elas. Em um estilo OO tradicional, esses sistemas
// poderiam ser métodos nas próprias classes, mas isso é muito bagunçado; coisas
// como geração de código ficariam embarcadas na AST. Esse padrão retifica isso.

struct Enquanto;
struct Block;
struct SejaDecl;
struct Atrib;

struct SymExpr;
struct IntExpr;
struct RealExpr;
struct LogExpr;
struct UnaryExpr;
struct BinExpr;

// Visitante abstrato da AST
struct AST_visitor {
    virtual ~AST_visitor() = default;
    virtual void visit(const Enquanto &node) = 0;
    virtual void visit(const Block &node)    = 0;
    virtual void visit(const SejaDecl &node) = 0;
    virtual void visit(const Atrib &node)    = 0;

    virtual void visit(const SymExpr &node)   = 0;
    virtual void visit(const IntExpr &node)   = 0;
    virtual void visit(const RealExpr &node)  = 0;
    virtual void visit(const LogExpr &node)   = 0;
    virtual void visit(const UnaryExpr &node) = 0;
    virtual void visit(const BinExpr &node)   = 0;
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
    std::unique_ptr<Stmt> body;

    Enquanto(std::unique_ptr<Expr> condition, std::unique_ptr<Stmt> body)
        : condition(std::move(condition)), body(std::move(body)) {}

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
struct SejaDecl : Stmt {
    Symbol_id sym;
    std::unique_ptr<Expr> init_expr;

    SejaDecl(Symbol_id id, std::unique_ptr<Expr> init_expr)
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
struct SymExpr : Expr {
    Symbol_id sym;
    SymExpr(Symbol_id id): sym(id) {}
    void accept(AST_visitor &v) const override { v.visit(*this); }
};

// Inteiros literais
struct IntExpr : Expr {
    int num;
    IntExpr(int num): num(num) {}
    void accept(AST_visitor &v) const override { v.visit(*this); }
};

// Reais literais
struct RealExpr : Expr {
    double num;
    RealExpr(double num): num(num) {}
    void accept(AST_visitor &v) const override { v.visit(*this); }
};

// Lógicos literais (verdadeiro e falso)
struct LogExpr : Expr {
    bool val;
    LogExpr(bool val): val(val) {}
    void accept(AST_visitor &v) const override { v.visit(*this); }
};

// Expressão unária; negação aritmética e lógica apenas
struct UnaryExpr : Expr {
    UnaryOp op;
    std::unique_ptr<Expr> rhs;

    UnaryExpr(UnaryOp op, std::unique_ptr<Expr> rhs)
        : op(op), rhs(std::move(rhs)) {}

    void accept(AST_visitor &v) const override { v.visit(*this); }
};

// Expressão binária; todos os operadores (exceto 'não') permitidos
struct BinExpr : Expr {
    Operator op;
    std::unique_ptr<Expr> lhs, rhs;

    BinExpr(Operator op, std::unique_ptr<Expr> lhs, std::unique_ptr<Expr> rhs)
        : op(op), lhs(std::move(lhs)), rhs(std::move(rhs)) {}

    void accept(AST_visitor &v) const override { v.visit(*this); }
};

// Impressão legível da AST, para fins de depuração do compilador. A árvore é
// impressa em um formato semelhante ao lisp, sem fontes de ambiguidade como
// precedência ou associatividade
void ast_print(const AST_node &node);

#endif // RASCUNHO_AST_H
