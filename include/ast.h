#ifndef RASCUNHO_AST_H
#define RASCUNHO_AST_H

#include <cstdint>
#include <memory>

#include "symbols.h"

// Define a representação de árvore sintática abstrata (AST) para o código

// Operadores unários na linguagem rascunho
typedef enum {
    UNOP_NEG,   // 'não'
    UNOP_MINUS, // '-'
    NUM_UNOPS,
} UnaryOp;

// Representações textuais dos operadores unários
extern const char *const unary_text [NUM_UNOPS];

// Operadores (binários) na linguagem rascunho
typedef enum {
    OP_SUB = 0,    // '-'
    OP_ADD,        // '+'
    OP_MUL,        // '*'
    OP_DIV,        // '/'
    OP_IDIV,       // '//'
    OP_LESS,       // '<'
    OP_GREATER,    // '>'
    OP_LESS_EQ,    // '<='
    OP_GREATER_EQ, // '>='
    OP_EQUAL,      // '=='
    OP_NOT_EQUAL,  // '!='
    OP_DISJ,       // 'ou'
    OP_CONJ,       // 'e'
    NUM_OPERATORS,
} Operator;

// Representações textuais dos operadores, definidas no arquivo src/enums.cpp.
// Ao modificar a enumeração acima, seja responsável e atualize esse vetor também
extern const char *const operator_text [NUM_OPERATORS];

// O padrão "Visitor" ou visitante permite desacoplar as classes da AST dos
// sistemas que operam sobre elas. Em um estilo OO tradicional, esses sistemas
// poderiam ser métodos nas próprias classes, mas isso é muito bagunçado; coisas
// como geração de código ficariam embarcadas na AST. Esse padrão retifica isso.

#define ACCEPT() void accept(AST_visitor &v) override { v.visit(*this); }

struct SejaDecl;

struct SymbolExpr;
struct IntExpr;
struct RealExpr;
struct LogExpr;
struct UnaryExpr;
struct BinExpr;

// Visitante abstrato da AST
struct AST_visitor {
    virtual void visit(SejaDecl &node) = 0;

    virtual void visit(SymbolExpr &node) = 0;
    virtual void visit(IntExpr &node)    = 0;
    virtual void visit(RealExpr &node)   = 0;
    virtual void visit(LogExpr &node)    = 0;
    virtual void visit(UnaryExpr &node)  = 0;
    virtual void visit(BinExpr &node)    = 0;
};

// Nó genérico da AST
struct AST_node { virtual void accept(AST_visitor &v) = 0; };

// Instrução genérica
struct Stmt : AST_node {};

// Expressão genérica
struct Expr : AST_node {};

// Declaração de variável ('seja')
struct SejaDecl : Stmt {
    symbol_t identifier_sym;
    std::unique_ptr<Expr> initializer_expr;

    SejaDecl(symbol_t id, std::unique_ptr<Expr> init_expr)
        : identifier_sym(id), initializer_expr(std::move(init_expr)) {}

    ACCEPT();
};

// Acesso a símbolo (variável ou constante)
struct SymbolExpr : Expr {
    symbol_t sym;
    SymbolExpr(symbol_t sym): sym(sym) {}
    ACCEPT();
};

// Inteiros literais
struct IntExpr : Expr {
    uint32_t integral;
    IntExpr(uint32_t integral): integral(integral) {}
    ACCEPT();
};

// Reais literais
struct RealExpr : Expr {
    double real;
    RealExpr(double real): real(real) {}
    ACCEPT();
};

// Lógicos literais (verdadeiro e falso)
struct LogExpr : Expr {
    bool logic;
    LogExpr(bool logic): logic(logic) {}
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
void ast_print(AST_node &node, const StringInterner &identifiers);

#undef ACCEPT
#endif // RASCUNHO_AST_H
