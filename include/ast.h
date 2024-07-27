#ifndef RASCUNHO_AST_H
#define RASCUNHO_AST_H

#include <cstdint>
#include <memory>

// Define a representação de árvore sintática abstrata (AST) para o código
// NOTA: suporte apenas para expressões por enquanto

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

struct IntExpr;
struct RealExpr;
struct LogExpr;
struct UnaryExpr;
struct BinExpr;

// Visitante abstrato da AST
struct AST_visitor {
    virtual void visit(IntExpr &node) = 0;
    virtual void visit(RealExpr &node) = 0;
    virtual void visit(LogExpr &node) = 0;
    virtual void visit(UnaryExpr &node) = 0;
    virtual void visit(BinExpr &node) = 0;
};

// Expressão genérica na AST; classe abstrata
struct Expr { virtual void accept(AST_visitor &v) = 0; };

// Inteiros literais na AST
struct IntExpr : Expr {
    uint32_t integral;
    IntExpr(uint32_t integral): integral(integral) {}
    ACCEPT();
};

// Reais literais na AST
struct RealExpr : Expr {
    double real;
    RealExpr(double real): real(real) {}
    ACCEPT();
};

// Lógicos literais (verdadeiro e falso) na AST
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
    ACCEPT()
};

// Expressão binária; todos os operadores (exceto 'não') permitidos
struct BinExpr : Expr {
    Operator op;
    std::unique_ptr<Expr> lhs, rhs;
    BinExpr(Operator op, std::unique_ptr<Expr> lhs, std::unique_ptr<Expr> rhs)
        : op(op), lhs(std::move(lhs)), rhs(std::move(rhs)) {}
    ACCEPT()
};

// Visitante concreto que imprime a AST de forma legível
class Printer : public AST_visitor {
    int indent_level = 0; // nível de indentação atual
    void print_indent() const;

    void visit(IntExpr &node) override;
    void visit(RealExpr &node) override;
    void visit(LogExpr &node) override;
    void visit(UnaryExpr &node) override;
    void visit(BinExpr &node) override;
};

#undef ACCEPT
#endif // RASCUNHO_AST_H
