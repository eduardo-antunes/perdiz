#include <memory>
#include <string_view>
#include <fmt/format.h>

#include "ast.h"
#include "table.h"
#include "tipos.h"
#include "tokens.h"
#include "scanner.h"
#include "parser.h"

using std::unique_ptr;
using std::make_unique;
using std::string_view;
using fmt::format;
using fmt::print;

// Fornece um par operador-precedência para tokens que correspondem a operadores
constexpr static std::pair<Operator, int> operator_info(Token tok) {
#   define R(tok, op, prec) case tok: return {op, prec}
    switch(tok) {
        //  TOKEN            OPERADOR        PRECEDÊNCIA
        R ( TOK_DISJ       , OP_DISJ       ,           0 );
        R ( TOK_CONJ       , OP_CONJ       ,           1 );
        R ( TOK_EQUAL_EQ   , OP_EQUAL      ,           2 );
        R ( TOK_BANG_EQ    , OP_NOT_EQUAL  ,           2 );
        R ( TOK_LESS       , OP_LESS       ,           3 );
        R ( TOK_LESS_EQ    , OP_LESS_EQ    ,           3 );
        R ( TOK_GREATER    , OP_GREATER    ,           3 );
        R ( TOK_GREATER_EQ , OP_GREATER_EQ ,           3 );
        R ( TOK_PLUS       , OP_ADD        ,           4 );
        R ( TOK_MINUS      , OP_SUB        ,           4 );
        R ( TOK_STAR       , OP_MUL        ,           5 );
        R ( TOK_SLASH      , OP_DIV        ,           5 );
        R ( TOK_DSLASH     , OP_IDIV       ,           5 );
        default: return { static_cast<Operator> (-1), -1 }; // inválido
    }
#   undef R
}

// Analisador sintático
class Parser {
public:
    bool panic_ = false;
    bool had_error_ = false;
    Parser(const char *source_code): scan_(source_code) {
            current_tok_ = scan_.get_token();
            table_ = make_unique<SymTable>();
        }

private:
    Scanner scan_;
    unique_ptr<SymTable> table_;
    Token current_tok_;

    // Avança para o próximo token, retornando o atual
    Token advance_token() {
        Token tok = current_tok_;
        current_tok_ = scan_.get_token();
        return tok;
    }

    // Método principal para a comunicação de erros ao usuário. Reporta um erro
    // em uma posição específica com uma mensagem
    void report_error(string_view message, int line, int col) {
        if (panic_) return; // em modo de pânico, erros são ignorados
        print(stderr, "[!] Erro na linha {}, coluna {}: {}\n", line, col, message);
        // Modo de pânico é ativado quando um erro ocorre. Isso previne o
        // problema da cascata de erros quando o estado do parser é indefinido
        panic_ = true;
        had_error_ = true;
    }

    // Reporta um erro relativo ao token atual
    void report_error(string_view message) {
        report_error(message, scan_.line_, scan_.col_);
    }

    // Reporta um erro de token inesperado relativo ao token atual. Esse é um
    // tipo de erro bastante frequente
    void report_unexpected() {
        if(current_tok_ == TOK_END) {
            report_error("final inesperado do código-fonte");
            return;
        }
        auto msg = format("símbolo inesperado '{}'", scan_.peek_text());
        report_error(msg);
    }

    // Reporta um erro de token inesperado relativo ao token atual em situações
    // onde esperava-se uma certa categoria de token, descrita na mensagem
    void report_unexpected(string_view message) {
        if (panic_) return;
        report_unexpected();
        print(stderr, "[?] Esperava {} nessa posição\n", message);
    }

    // Reporta um erro de token inesperado relativo ao token atual em situações
    // onde esperava-se um token específico
    inline void report_unexpected(Token expected) {
        report_unexpected(token_user_text[expected]);
    }

    // Processa uma instrução qualquer
    unique_ptr<Stmt> statement() {
        unique_ptr<Stmt> ret = nullptr;
        switch(current_tok_) {
            case TOK_SEJA:
                // Se esse for o único ponto de onde se processam declarações
                // seja, o check do token no começo da mesma é desnecessário
                ret = seja_declaration();
                break;
            case TOK_IDENT:
            case TOK_CONST:
                ret = atrib();
                break;
            default:
                report_unexpected();
        }
        while(current_tok_ == TOK_SEMI)
            advance_token();
        return ret;
    }

    // Processa uma declaração de variável ou constante. Introduz um novo
    // símbolo no escopo atual, o que se reflete na tabela
    unique_ptr<SejaDecl> seja_declaration() {
        if(current_tok_ != TOK_SEJA) {
            report_unexpected(TOK_SEJA);
            return nullptr;
        }
        advance_token(); // consome 'seja'
        switch(current_tok_) {
            case TOK_IDENT:
            case TOK_CONST:
                break;
            default:
                report_unexpected("um identificador");
                return nullptr;
        }
        // Checar erros de redeclaração antes de adicionar o símbolo à tabela
        string_view name = scan_.peek_text();
        if(table_->symbol(name) >= 0) {
            const char *kind = (current_tok_ == TOK_IDENT) ?
                "variável" : "constante";
            auto msg = format("{} '{}' já havia sido declarada", kind, name);
            report_error(msg);
            return nullptr;
        }
        advance_token(); // consome identificador

        Tipo tipo = TIPO_DESCONHECIDO;
        if(current_tok_ == TOK_TIPO) {
            tipo = static_cast<Tipo>(scan_.last_int());
            advance_token(); // consome a anotação de tipo
        }
        if(current_tok_ != TOK_EQUAL) {
            report_unexpected(TOK_EQUAL);
            return nullptr;
        }
        advance_token(); // consome '='
        auto expr = expression();
        if(expr == nullptr) return nullptr;

        Symbol sym = table_->insert(name, tipo);
        return make_unique<SejaDecl>(sym, std::move(expr));
    }

    // Processa uma atribuição simples
    unique_ptr<Atrib> atrib() {
        string_view name = scan_.peek_text();
        if(current_tok_ == TOK_CONST) {
            auto msg = format("não é possível alterar o valor da constante '{}'", name);
            report_error(msg);
            return nullptr;
        }
        Symbol sym;
        advance_token(); // consome identificador
        if((sym = table_->symbol(name)) < 0) {
            auto msg = format("variável '{}' não foi declarada", name);
            report_error(msg);
            return nullptr;
        }
        if(current_tok_ != TOK_EQUAL) {
            report_unexpected(TOK_EQUAL);
            return nullptr;
        }
        advance_token(); // consome '='
        auto expr = expression();
        if(expr == nullptr) return nullptr;
        return make_unique<Atrib>(sym, std::move(expr));
    }

    // Processa uma expressão completa
    unique_ptr<Expr> expression();

    // Expressões primárias: literais, identificadores e parênteses
    unique_ptr<Expr> primary_expr() {
        Symbol sym;
        string_view name;
        unique_ptr<Expr> node = nullptr;
        int line, col;
        switch(current_tok_) {
            case TOK_IDENT:
            case TOK_CONST:
                // Checa se o símbolo havia sido declarado antes
                name = scan_.peek_text();
                sym = table_->symbol(name);
                if(sym < 0) {
                    const char *kind = (current_tok_ == TOK_IDENT) ?
                        "variável" : "constante";
                    auto msg = format("{} desconhecida '{}'", kind, name);
                    report_error(msg);
                } else {
                    node = make_unique<SymExpr>(sym);
                }
                break;
            case TOK_INTEIRO:
                node = make_unique<IntExpr>(scan_.last_int());
                break;
            case TOK_REAL:
                node = make_unique<RealExpr>(scan_.last_real());
                break;
            case TOK_LOGICO:
                node = make_unique<LogExpr>(scan_.last_bool());
                break;
            case TOK_OPEN_PAREN:
                line = scan_.line_, col = scan_.col_;
                advance_token();
                // A expressão entre parênteses pode ser vazia
                if(current_tok_ == TOK_CLOSE_PAREN)
                    break;
                node = expression();
                if(current_tok_ != TOK_CLOSE_PAREN)
                    report_error("parêntese aberto não foi fechado", line, col);
                break;
            default:
                report_unexpected("um valor qualquer ou expressão entre parênteses");
        }
        // Sempre avançamos pelo menos um token nesse método, a fim de evitar
        // que o parser trave
        advance_token();
        return node;
    }

    // Expressões unárias: negação lógica e aritmética
    unique_ptr<Expr> unary_expr() {
        UnaryOp op;
        switch(current_tok_) {
            case TOK_MINUS:
                op = UNOP_MINUS;
                break;
            case TOK_NEG:
                op = UNOP_NEG;
                break;
            default:
                return primary_expr();
        }
        advance_token();
        auto rhs = unary_expr(); // recursivo: associatividade pela direita
        if(rhs == nullptr) return nullptr;
        return make_unique<UnaryExpr>(op, std::move(rhs));
    }

    // Lado direito de expressões binárias com uma certa precedência
    unique_ptr<Expr> binary_rhs(int min_precedence, unique_ptr<Expr> lhs) {
        // Série de pares (t, u), onde t é um operador binário e u é uma
        // expressão unária; consome apenas operadores com precedência acima
        // do mínimo fornecido
        while(true) {
            auto [op, prec] = operator_info(current_tok_);
            if(prec < min_precedence) return lhs; // acabamos
            advance_token();
            auto rhs = unary_expr();
            if(rhs == nullptr) return nullptr;

            // Devemos agora observar a precedência do próximo operador para
            // saber onde a expressão unária que acabamos de processar se encaixa
            auto [_, next_prec] = operator_info(current_tok_);
            if(prec < next_prec) {
                rhs = binary_rhs(prec + 1, std::move(rhs));
                if(rhs == nullptr) return nullptr;
            }
            lhs = make_unique<BinExpr>(op, std::move(lhs), std::move(rhs));
        }
    }

    // Expressões binárias
    unique_ptr<Expr> binary_expr() {
        auto lhs = unary_expr();
        if(lhs == nullptr) return nullptr;
        // Precedência mínima nesse ponto é a mais baixa possível
        return binary_rhs(0, std::move(lhs));
    }

public:
    // Processa programa completo
    unique_ptr<AST_node> program() {
        std::vector<unique_ptr<Stmt>> stmts;
        while(current_tok_ != TOK_END) {
            auto node = statement();
            if(node == nullptr) {
                // Sincronização simples em caso de pânico
                do advance_token();
                while(current_tok_ != TOK_SEJA && current_tok_ != TOK_END);
                panic_ = false;
                continue;
            }
            stmts.push_back(std::move(node));
        }
        if(current_tok_ != TOK_END) {
            report_unexpected(TOK_END);
            return nullptr;
        }
        return make_unique<Program>(std::move(stmts));
    }

    unique_ptr<SymTable> table() { return std::move(table_); }
};

unique_ptr<Expr> Parser::expression() {
    return binary_expr();
}

// Realiza a análise sintática do código-fonte fornecido, produzindo uma AST
// (árvore sintática abstrata) como resultado de sua operação
ParseResult parse(const char *source_code) {
    Parser parse(source_code);
    auto ast = parse.program();
    if(parse.had_error_)
        return { nullptr, parse.table() };
    return { std::move(ast), parse.table() };
}
