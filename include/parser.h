#ifndef RASCUNHO_PARSER_H
#define RASCUNHO_PARSER_H

#include "op.h"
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

    // Tratamento de erros -----------------------------------------------------

    // Wrapper simples do método report que leva em consideração a questão
    // do modo de pânico. O método normal é ainda útil para a reportagem de
    // avisos e dicas, que não precisam de pânico
    template<typename T, typename... Args>
    void report_error(Args... args) {
        if (panic_) return;
        panic_ = true;
        report<T>(std::forward<Args>(args)...);
    }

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

    std::unique_ptr<Expr> expression   (Tipo &tipo);
    std::unique_ptr<Expr> primary_expr (Tipo &tipo);
    std::unique_ptr<Expr> unary_expr   (Tipo &tipo);

    std::unique_ptr<Expr> binary_expr  (Tipo &tipo);
    std::unique_ptr<Expr> binary_rhs(int min_precedence,
            std::unique_ptr<Expr> lhs, Loc lhs_loc, Tipo &tipo);

    bool check_tipos(Tipo lhs, Loc lhs_loc, Operator op,
            Tipo rhs, Loc rhs_loc);
};

// Diagnósticos sintáticos e semânticos
namespace parse_diag {

    // Erro genérico. Não usar demais!
    class unique_err : public Error {
    public:
        unique_err(Loc loc, const char *msg)
            : Error(loc), message_(msg) {}
        std::string message() const { return std::string(message_); }

    private:
        const char *message_;
    };

    // Token inesperado no fluxo de tokens. Esse é um erro bastante comum
    class unexpected_token : public Error {
    public:
        unexpected_token(Token tok, Token_t expected)
            : Error(tok.loc), tok_(tok.tipo)
            , expected_({expected}) {}

        unexpected_token(Token tok, std::vector<Token_t> expected_toks)
            : Error(tok.loc), tok_(tok.tipo)
            , expected_(expected_toks) {}

        std::string message() const;

    private:
        Token_t tok_;
        std::vector<Token_t> expected_; // NOTA pelo menos um elemento aqui
    };

    // Variação do erro de token inesperado que permite uma mensagem arbitrária
    class unexpected_token2 : public Error {
        public:
            unexpected_token2(Token tok, const char *expected)
                : Error(tok.loc), tok_(tok.tipo), msg_(expected) {}
            std::string message() const;

        private:
            Token_t tok_;
            const char *msg_;
    };

    // Referência à um símbolo que não foi definido
    class undefined_ref : public Error {
    public:
        undefined_ref(Loc loc, std::string_view identifier, bool is_const)
            : Error(loc), id_(identifier), is_const_(is_const) {}
        std::string message() const;

    private:
        std::string_view id_;
        bool is_const_;
    };

    // Redeclaração de um símbolo em um escopo
    class redeclaration : public Error {
    public:
        redeclaration(Loc loc, std::string_view identifier, bool is_const)
            : Error(loc), id_(identifier), is_const_(is_const) {}
        std::string message() const;

    private:
        std::string_view id_;
        bool is_const_;
    };

    // Tipo incorreto em um operando
    class incorrect_type : public Error {
        public:
            incorrect_type(Loc loc, Tipo tipo, Tipo expected)
                : Error(loc), tipo_(tipo), expected_({expected}) {}

            incorrect_type(Loc loc, Tipo tipo, std::vector<Tipo> expected_tipos)
                : Error(loc), tipo_(tipo), expected_(expected_tipos) {}

            std::string message() const;

        private:
            Tipo tipo_;
            std::vector<Tipo> expected_;
    };

    // Tentativa de alterar uma constante
    class change_const : public Error {
    public:
        change_const(Loc loc, std::string_view identifier)
            : Error(loc), id_(identifier) {}
        std::string message() const;

    private:
        std::string_view id_;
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
