#ifndef RASCUNHO_PARSER_H
#define RASCUNHO_PARSER_H

#include "str.h"
#include "ast.h"
#include "symbols.h"
#include "scanner.h"
#include "tipos.h"

#include <memory>

// Analisador sintático
class Parser {
public:
    bool had_error_ = false;             // ocorreu um erro na análise
    std::unique_ptr<Sym_table> table_;   // tabela de símbolos
    std::unique_ptr<String_repo> names_; // indentificadores utilizados

    Parser(const char *source_code);
    std::unique_ptr<AST_node> program(); // processa um programa completo

private:
    bool panic_ = false; // modo de pânico
    Scanner scan_;       // analisador léxico
    Token_ current_tok_;  // token atual (lookahead)
    Namespace ns_;       // resolução de nomes

    Token_ advance_token();
    Str intern_token();
    void sync();

    // Mensagens de erros (errors.cpp) -----------------------------------------

    void report_error(std::string_view message, Loc loc);
    void report_error(std::string_view message);

    // Erros de tokens inesperados ou ausência de tokens esperados
    void report_unexpected(std::string_view message);
    void report_unexpected(Token_ expected);
    void report_unexpected();

    // Reporta um erro relativo a uma variável/constante
    void report_sym(std::string_view reason);

    // Instruções (stmt.cpp) ---------------------------------------------------

    std::unique_ptr<Stmt> enquanto();
    std::unique_ptr<Stmt> se();
    std::unique_ptr<Caso> caso(Tipo control_t);
    std::unique_ptr<Stmt> escolha();
    std::unique_ptr<Stmt> seja();
    std::unique_ptr<Stmt> atrib();

    std::unique_ptr<Stmt> stmt();
    std::unique_ptr<Block> statements();
    std::unique_ptr<Block> block();

    // Expressões (expr.cpp) ---------------------------------------------------

    std::unique_ptr<Expr> expression(Tipo &res);
    std::unique_ptr<Expr> primary_expr(Tipo &res);
    std::unique_ptr<Expr> unary_expr(Tipo &res);
    std::unique_ptr<Expr> binary_expr(Tipo &res);

    std::unique_ptr<Expr> binary_rhs(int min_precedence,
            std::unique_ptr<Expr> lhs, Loc lhs_loc, Tipo &res);
};

// Representação de um programa após análise
struct Parse_result {
    std::unique_ptr<AST_node> ast;
    std::unique_ptr<Sym_table> table;
    std::unique_ptr<String_repo> names;
};

// Realiza a análise sintática/semântica do código-fonte fornecido
Parse_result parse(const char *source_code);

#endif // RASCUNHO_PARSER_H
