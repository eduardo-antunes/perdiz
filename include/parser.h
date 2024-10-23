#ifndef RASCUNHO_PARSER_H
#define RASCUNHO_PARSER_H

#include "str.h"
#include "ast.h"
#include "tipos.h"
#include "symbols.h"
#include "scanner.h"
#include "diagnostics.h"
#include "tokens.h"

#include <memory>

// Analisador sintático
class Parser : public DiagGen {
public:
    std::unique_ptr<Sym_table> table_;     // tabela de símbolos
    std::unique_ptr<String_repo> strings_; // strings internalizadas

    Parser(const char *source_code);
    std::unique_ptr<AST_node> parse_program(); // processa um programa completo

private:
    bool panic_ = false; // modo de pânico
    Scanner scan_;       // analisador léxico
    Token current_tok_;  // token atual (lookahead)
    Namespace names_;    // resolução de nomes

    Token advance_token();
    Str intern_token();
    void sync();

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

    std::unique_ptr<Expr> expression   (Tipo &res);
    std::unique_ptr<Expr> primary_expr (Tipo &res);
    std::unique_ptr<Expr> unary_expr   (Tipo &res);
    std::unique_ptr<Expr> binary_expr  (Tipo &res);

    std::unique_ptr<Expr> binary_rhs(int min_precedence,
            std::unique_ptr<Expr> lhs, Loc lhs_loc, Tipo &res);
};

// Diagnósticos sintáticos e semânticos
namespace parse_diag {

    // Token inesperado no fluxo de tokens. Esse é um erro bastante comum
    class unexpected_token : public Error {
    public:
        unexpected_token(Token tok)
            : Error(tok.loc), tok_(tok.tipo)
            , expected_({}) {}

        unexpected_token(Token tok, Token_t expected)
            : Error(tok.loc), tok_(tok.tipo)
            , expected_({expected}) {}

        unexpected_token(Token tok, std::vector<Token_t> expected_toks)
            : Error(tok.loc), tok_(tok.tipo)
            , expected_(expected_toks) {}

        std::string message() const {
            return ""; // temp
        };

    private:
        Token_t tok_;
        std::vector<Token_t> expected_;
    };

};

// Representação de um programa após análise
struct Parse_result {
    std::unique_ptr<AST_node> ast;
    std::unique_ptr<Sym_table> table;
    std::unique_ptr<String_repo> strings;
};

// Realiza a análise sintática/semântica do código-fonte fornecido
Parse_result parse(const char *source_code);

#endif // RASCUNHO_PARSER_H
