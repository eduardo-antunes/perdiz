#include "op.h"
#include "parser.h"
#include "tokens.h"
#include "tipos.h"

#include <memory>
using std::unique_ptr;
using std::make_unique;

#include <fmt/core.h>
using fmt::format;

// Processa uma expressão completa
unique_ptr<Expr> Parser::expression(Tipo &res) {
    return binary_expr(res);
}

// Expressões primárias: literais, identificadores e parênteses
unique_ptr<Expr> Parser::primary_expr(Tipo &res) {
    res = TIPO_AUSENTE;
    unique_ptr<Expr> node = nullptr;

    switch(current_tok_) {
        case TOK_IDENT:
        case TOK_CONST: {
            // Checa se essa não é uma referência inválida
            Str name = intern_token();
            Symbol_id sym = ns_.resolve(name);
            if(sym == NO_SYMBOL) {
                report_sym("desconhecida");
            } else {
                node = make_unique<Sym_expr>(sym);
                res = (*table_)[sym].tipo;
            }
            break;
        }
        case TOK_INTEIRO:
            node = make_unique<Int_expr>(scan_.last_int());
            res = TIPO_INTEIRO;
            break;
        case TOK_REAL:
            node = make_unique<Real_expr>(scan_.last_real());
            res = TIPO_REAL;
            break;
        case TOK_LOGICO:
            node = make_unique<Log_expr>(scan_.last_bool());
            res = TIPO_LOGICO;
            break;
        case TOK_TEXTO:
            node = make_unique<Str_expr>(scan_.last_texto());
            res = TIPO_TEXTO;
            break;
        case TOK_OPEN_PAREN: {
            Loc loc = scan_.loc();
            advance_token();
            // A expressão entre parênteses pode ser vazia
            if(current_tok_ == TOK_CLOSE_PAREN) break;
            node = expression(res);
            if(current_tok_ != TOK_CLOSE_PAREN)
                report_error("parêntese aberto não foi fechado", loc);
            break;
        }
        default:
            report_unexpected("um valor qualquer ou expressão entre parênteses");
    }
    // Em geral avançamos um token aqui, para previnir travamentos do parser.
    // No entanto, caso o próximo token seja uma chave, isso sugere que uma
    // expressão quebrada foi passada como parâmetro para uma estrutura de
    // controle - e, nesse caso, não devemos consumir a chave
    if(current_tok_ != TOK_OPEN_CURLY)
        advance_token();
    return node;
}

// Expressões unárias: negação lógica e aritmética
unique_ptr<Expr> Parser::unary_expr(Tipo &res) {
    UnaryOp op;
    Tipo esperado;
    switch(current_tok_) {
        case TOK_MINUS:
            op = UNOP_MINUS;
            esperado = TIPO_NUMERICO;
            break;
        case TOK_NEG:
            op = UNOP_NEG;
            esperado = TIPO_LOGICO;
            break;
        default:
            return primary_expr(res);
    }
    advance_token();
    Loc loc = scan_.loc();
    // Os operadores unários são associativos pela direita. A implicação
    // disso no código é que esse método deve chamar a si mesmo
    auto rhs = unary_expr(res);
    if(rhs == nullptr) return nullptr;

    // Verificação de tipo
    if(!TIPO_ACEITO(esperado, res)) {
        auto msg = format("esperava operando do tipo {}, obtive {}",
                tipo_text(esperado), tipo_text(res));
        report_error(msg, loc);
        return nullptr;
    }
    return make_unique<Unary_expr>(op, std::move(rhs));
}

// Expressões binárias
unique_ptr<Expr> Parser::binary_expr(Tipo &res) {
    Loc loc = scan_.loc();
    auto lhs = unary_expr(res);
    if(lhs == nullptr) return nullptr;
    // Precedência mínima nesse ponto é a mais baixa possível
    return binary_rhs(0, std::move(lhs), loc, res);
}

// Lado direito de expressões binárias com uma certa precedência
unique_ptr<Expr> Parser::binary_rhs(int min_precedence, unique_ptr<Expr> lhs,
        Loc lhs_loc, Tipo &res) {
    // Série de pares (op, expr), onde op é um operador binário e expr é uma
    // expressão unária; consome apenas operadores com precedência acima
    // do mínimo fornecido
    Tipo lhs_t = res, rhs_t;
    while(true) {
        auto [op, prec] = binop(current_tok_);
        if(prec < min_precedence) return lhs; // acabamos
        advance_token();

        Loc rhs_loc = scan_.loc();
        auto rhs = unary_expr(rhs_t);
        if(rhs == nullptr) return nullptr;

        // Devemos agora observar a precedência do próximo operador para
        // saber onde a expressão unária que acabamos de processar se
        // encaixa. Esse é o coração do algoritmo
        auto [_, next_prec] = binop(current_tok_);
        if(prec < next_prec) {
            rhs = binary_rhs(prec + 1, std::move(rhs), rhs_loc, rhs_t);
            if(rhs == nullptr) return nullptr;
        }

        // Verificação de tipos
        if((op == OP_EQUAL || op == OP_NOT_EQUAL)
                && lhs_t != rhs_t) {
            auto msg = format("esperava operandos de mesmo tipo, obtive {} e {}",
                    tipo_text(lhs_t), tipo_text(rhs_t));
            report_error(msg, lhs_loc);
            return nullptr;
        }

        bool erro = false;
        auto [esperado, resultado] = binop_tipos(op);
        if(!TIPO_ACEITO(esperado, lhs_t)) {
            auto msg = format("esperava operando esquerdo do tipo {}, obtive {}",
                    tipo_text(esperado), tipo_text(lhs_t));
            report_error(msg, lhs_loc);
            erro = true;
        }
        if(!TIPO_ACEITO(esperado, rhs_t)) {
            if(erro) panic_ = false; // reporta ambos os erros
            auto msg = format("esperava operando direito do tipo {}, obtive {}",
                    tipo_text(esperado), tipo_text(rhs_t));
            report_error(msg, rhs_loc);
            erro = true;
        }
        if(erro) return nullptr;
        res = resultado;
        if(res == TIPO_NUMERICO) {
            // O tipo numérico é uma ficção. Ele indica que o resultado será
            // real se ao menos um dos operandos for real; do contrário, o
            // resultado deverá ser inteiro
            res = (lhs_t == TIPO_REAL || rhs_t == TIPO_REAL) ?
                TIPO_REAL : TIPO_INTEIRO;
        }
        lhs = make_unique<Bin_expr>(op, std::move(lhs), std::move(rhs));
        lhs_t = res;
    }
}
