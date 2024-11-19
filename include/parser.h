#ifndef RASCUNHO_PARSER_H
#define RASCUNHO_PARSER_H

#include "op.h"
#include "str.h"
#include "ast.h"
#include "tipos.h"
#include "tokens.h"
#include "symbols.h"
#include "scanner.h"
#include "diagnostics/core.h"

#include <memory>

// Analisador sintático
class Parser : public Doctor {
public:
    std::unique_ptr<Sym_table> table_;     // tabela de símbolos
    std::unique_ptr<String_repo> strings_; // strings internalizadas

    Parser(const char *source_code, Diagnostics &diags);
    std::unique_ptr<AST_node> parse_program(); // processa um programa completo

private:
    bool panic_ = false; // modo de pânico
    Scanner scan_;       // analisador léxico
    Token current_tok_;  // token atual (lookahead)
    Namespace names_;    // resolução de nomes

    void advance_token();
    Str intern_token();
    void sync();

    // Tratamento de erros -----------------------------------------------------

    // Wrapper do método report feito especificamente para erros sintáticos.
    // Tais erros devem ser reportados e fazer com que o parser entre em pânico,
    // a não ser que ele já esteja
    template<typename T, typename... Args>
    void report_syntax(Args... args) {
        if (panic_) return;
        panic_ = true;
        report<T>(std::forward<Args>(args)...);
    }

    // Estruturas de repetição -> loops.cpp ------------------------------------

    std::unique_ptr<Stmt> enquanto();
    std::unique_ptr<Stmt> para();
    std::unique_ptr<ParaRegular> para_regular(Loc id_loc, Str name);
    std::unique_ptr<ParaPascal> para_pascal(Loc id_loc, Str name);

    // Estruturas condicionais -> cond.cpp -------------------------------------

    std::unique_ptr<Stmt> se();
    std::unique_ptr<Caso> caso(Tipo_primitivo control_t);
    std::unique_ptr<Stmt> escolha();

    // Declarações -> decl.cpp -------------------------------------------------

    std::unique_ptr<Tipo> type_annotation();
    std::unique_ptr<Stmt> seja();

    // Instruções em geral -> stmt.cpp -----------------------------------------

    std::unique_ptr<Stmt> atrib();

    std::unique_ptr<Stmt> stmt();
    std::unique_ptr<Block> statements(bool end_curly = false);
    std::unique_ptr<Block> block(bool def_scope = true);

    // Expressões -> expr.cpp ---------------------------------------------------

    std::unique_ptr<Expr> expression(Tipo_primitivo &tipo);
    std::unique_ptr<Expr> primary_expr(Tipo_primitivo &tipo);
    std::unique_ptr<Expr> unary_expr(Tipo_primitivo &tipo);

    std::unique_ptr<Expr> binary_expr(Tipo_primitivo &tipo);
    std::unique_ptr<Expr> binary_rhs(int min_precedence,
            std::unique_ptr<Expr> lhs, Loc lhs_loc, Tipo_primitivo &tipo);

    bool check_tipos(Tipo_primitivo lhs, Loc lhs_loc, Operator op,
            Tipo_primitivo rhs, Loc rhs_loc);
};

#endif // RASCUNHO_PARSER_H
