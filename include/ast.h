#ifndef RASCUNHO_AST_H
#define RASCUNHO_AST_H

#include <memory>
#include <vector>
#include "symbols.h"
#include "op.h"

// Define a representação de árvore sintática abstrata (AST) para o código

// O padrão "Visitor" ou visitante permite desacoplar as classes da AST dos
// sistemas que operam sobre elas. Em um estilo OO tradicional, esses sistemas
// poderiam ser métodos nas próprias classes, mas isso é muito bagunçado; coisas
// como geração de código ficariam embarcadas na AST. Esse padrão retifica isso.

#define ACCEPT() void accept(AST_visitor &v) override { v.visit(*this); }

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
    virtual void visit(Enquanto &node) = 0;
    virtual void visit(Block &node)    = 0;
    virtual void visit(SejaDecl &node) = 0;
    virtual void visit(Atrib &node)    = 0;

    virtual void visit(SymExpr &node)   = 0;
    virtual void visit(IntExpr &node)   = 0;
    virtual void visit(RealExpr &node)  = 0;
    virtual void visit(LogExpr &node)   = 0;
    virtual void visit(UnaryExpr &node) = 0;
    virtual void visit(BinExpr &node)   = 0;
};

// Nó genérico da AST
struct AST_node {
    virtual ~AST_node() = default;
    virtual void accept(AST_visitor &v) = 0;
};

struct Stmt : AST_node {}; // instrução genérica
struct Expr : AST_node {}; // expressão genérica

// Estrutura de repetição enquanto
struct Enquanto : Stmt {
    std::unique_ptr<Expr> condition;
    std::unique_ptr<Block> body;

    Enquanto(std::unique_ptr<Expr> condition, std::unique_ptr<Block> body)
        : condition(std::move(condition)), body(std::move(body)) {}
    ACCEPT();
};

// Bloco de instruções
struct Block : Stmt {
    std::vector<std::unique_ptr<Stmt>> statements;

    Block(std::vector<std::unique_ptr<Stmt>> &&stmts)
        : statements(std::move(stmts)) {}
    ACCEPT();
};

// Declaração de variável ou constante ('seja')
struct SejaDecl : Stmt {
    SymbolId sym;
    std::unique_ptr<Expr> init_expr;

    SejaDecl(SymbolId id, std::unique_ptr<Expr> init_expr)
        : sym(id), init_expr(std::move(init_expr)) {}
    ACCEPT();
};

// Atribuição de variável
struct Atrib : Stmt {
    SymbolId sym;
    std::unique_ptr<Expr> expr;

    Atrib(SymbolId id, std::unique_ptr<Expr> expr)
        : sym(id), expr(std::move(expr)) {}
    ACCEPT();
};

// Acesso a variável ou constante
struct SymExpr : Expr {
    SymbolId sym;
    SymExpr(SymbolId id): sym(id) {}
    ACCEPT();
};

// Inteiros literais
struct IntExpr : Expr {
    int val;
    IntExpr(uint32_t val): val(val) {}
    ACCEPT();
};

// Reais literais
struct RealExpr : Expr {
    double val;
    RealExpr(double val): val(val) {}
    ACCEPT();
};

// Lógicos literais (verdadeiro e falso)
struct LogExpr : Expr {
    bool val;
    LogExpr(bool val): val(val) {}
    ACCEPT();
};

// Expressão unária; negação aritmética e lógica apenas
struct UnaryExpr : Expr {
    UnaryOp op;
    std::unique_ptr<Expr> rhs;

    UnaryExpr(UnaryOp op, std::unique_ptr<Expr> rhs)
        : op(op), rhs(std::move(rhs)) {}
    ACCEPT();
};

// Expressão binária; todos os operadores (exceto 'não') permitidos
struct BinExpr : Expr {
    Operator op;
    std::unique_ptr<Expr> lhs, rhs;

    BinExpr(Operator op, std::unique_ptr<Expr> lhs, std::unique_ptr<Expr> rhs)
        : op(op), lhs(std::move(lhs)), rhs(std::move(rhs)) {}
    ACCEPT();
};

// Impressão legível da AST
void ast_print(AST_node &node);

#undef ACCEPT
#endif // RASCUNHO_AST_H
