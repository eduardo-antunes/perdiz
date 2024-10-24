#include "ast.h"
#include "op.h"
#include "symbols.h"
#include "tokens.h"
#include "tipos.h"

#include <vector>
#include <memory>
#include <cassert>
using std::unique_ptr;
using std::make_unique;
using std::vector;

#include <fmt/core.h>
using fmt::format;

#include "parser.h"
using namespace parse_diag;

// Processa uma expressão completa
unique_ptr<Expr> Parser::expression(Tipo &res) {
    return binary_expr(res);
}

// Expressões primárias: literais, identificadores e parênteses
unique_ptr<Expr> Parser::primary_expr(Tipo &tipo) {
    Loc open_paren;
    bool is_const = false;
    Symbol_id sym;
    Str name;

    tipo = TIPO_AUSENTE; // inicialmente, não se sabe o tipo
    unique_ptr<Expr> expr = nullptr;
    switch(current_tok_.tipo) {
        case TOK_INTEIRO:
            tipo = TIPO_INTEIRO;
            expr = make_unique<Int_expr>(scan_.last_int());
            break;
        case TOK_REAL:
            tipo = TIPO_REAL;
            expr = make_unique<Real_expr>(scan_.last_real());
            break;
        case TOK_LOGICO:
            tipo = TIPO_LOGICO;
            expr = make_unique<Log_expr>(scan_.last_bool());
            break;
        case TOK_TEXTO:
            tipo = TIPO_TEXTO;
            expr = make_unique<Text_expr>(scan_.last_texto());
            break;

        // Acesso a uma variável ou constante
        case TOK_CONST:
            is_const = true;
            // fallthrough
        case TOK_IDENT:
            name = intern_token();
            sym = names_.resolve(name);
            if(sym == NO_SYMBOL) {
                // Referência indefinida :O
                report_error<undefined_ref>(current_tok_.loc,
                        scan_.peek_text(), is_const);
                // Consumimos o token para evitar travamentos
                advance_token();
                return nullptr;
            }
            tipo = table_->get_tipo(sym);
            expr = make_unique<Sym_expr>(sym);
            break;

        // Expressão entre parênteses
        case TOK_OPEN_PAREN:
            open_paren = current_tok_.loc;
            advance_token(); // consome '('
            expr = expression(tipo);
            if(current_tok_.tipo != TOK_CLOSE_PAREN) {
                report_error<unique_err>(open_paren,
                        "parêntese aberto não foi fechado");
                return nullptr;
            }
            break;

        default:
            // Erro: não foi encontrado um valor ou expressão entre parênteses!
            report_error<unexpected_token2>(current_tok_,
                    "um valor ou expressão entre parênteses");
            return nullptr;

    }
    assert(expr != nullptr && "[?] Faltou inicializar o valor de retorno");
    advance_token(); // consumimos o token aceito
    return expr;
}

// Expressões unárias: negação lógica e aritmética
unique_ptr<Expr> Parser::unary_expr(Tipo &tipo) {
    UnaryOp op;
    switch(current_tok_.tipo) {
        case TOK_MINUS:
            op = UNOP_MINUS;
            break;
        case TOK_NEG:
            op = UNOP_NEG;
            break;
        default:
            return primary_expr(tipo);
    }
    advance_token();
    Loc loc = current_tok_.loc;

    // Os operadores unários são associativos pela direita. A implicação
    // disso no código é que esse método deve chamar a si mesmo
    auto rhs = unary_expr(tipo);
    if(rhs == nullptr) return nullptr;

    // Verificação de tipo
    switch(op) {
        case UNOP_MINUS:
            if(tipo != TIPO_INTEIRO && tipo != TIPO_REAL) {
                report_error<incorrect_type>(loc, tipo,
                        vector{ TIPO_REAL, TIPO_INTEIRO });
                return nullptr;
            }
            break;
        case UNOP_NEG:
            if(tipo != TIPO_LOGICO) {
                report_error<incorrect_type>(loc, tipo, TIPO_LOGICO);
                return nullptr;
            }
        default:
            // nunca vai acontecer
            break;
    }
    return make_unique<Unary_expr>(op, std::move(rhs));
}

// Expressões binárias
unique_ptr<Expr> Parser::binary_expr(Tipo &tipo) {
    Loc loc = current_tok_.loc;
    auto lhs = unary_expr(tipo);
    loc.extend_to(current_tok_.loc);
    if(lhs == nullptr) return nullptr;
    // Precedência mínima nesse ponto é a mais baixa possível
    return binary_rhs(0, std::move(lhs), loc, tipo);
}

// Lado direito de expressões binárias com uma certa precedência
unique_ptr<Expr> Parser::binary_rhs(int min_precedence, unique_ptr<Expr> lhs,
        Loc lhs_loc, Tipo &tipo) {
    // Série de pares (op, expr), onde op é um operador binário e expr é uma
    // expressão unária; consome apenas operadores com precedência acima
    // do mínimo fornecido
    Tipo lhs_t = tipo, rhs_t;
    while(true) {
        auto [op, prec] = binop(current_tok_.tipo);
        if(prec < min_precedence) return lhs; // acabamos
        advance_token();

        Loc rhs_loc = current_tok_.loc;
        auto rhs = unary_expr(rhs_t);
        rhs_loc.extend_to(current_tok_.loc);
        if(rhs == nullptr) return nullptr;

        // Devemos agora observar a precedência do próximo operador para
        // saber onde a expressão unária que acabamos de processar se
        // encaixa. Esse é o coração do algoritmo
        auto [_, next_prec] = binop(current_tok_.tipo);
        if(prec < next_prec) {
            rhs = binary_rhs(prec + 1, std::move(rhs), rhs_loc, rhs_t);
            if(rhs == nullptr) return nullptr;
        }
        // Verificação de tipos
        bool correct_typewise = check_tipos(lhs_t, lhs_loc, op,
                rhs_t, rhs_loc, tipo);
        if(!correct_typewise) return nullptr;

        lhs = make_unique<Bin_expr>(op, std::move(lhs), std::move(rhs));
        lhs_t = tipo;
    }
}

// Verifica os tipos dos operandos de uma expressão binária, determinando o tipo
// do resultado caso tudo esteja correto
bool Parser::check_tipos(Tipo a, Loc a_loc, Operator op,
        Tipo b, Loc b_loc, Tipo &tipo) {
    bool ok = true;
    tipo::Checking c = operator_check(op);
    switch(c) {
        case tipo::CHECK_NUMERICO:
            if(a != TIPO_INTEIRO && a != TIPO_REAL) {
                report_error<incorrect_type>(a_loc, a,
                        vector{ TIPO_INTEIRO, TIPO_REAL });
                ok = false;
            }
            if(b != TIPO_INTEIRO && b != TIPO_REAL) {
                if(!ok) panic_ = false; // esse erro também deve ser reportado
                report_error<incorrect_type>(b_loc, b,
                        vector{ TIPO_INTEIRO, TIPO_REAL });
                ok = false;
            }
            break;
        case tipo::CHECK_LOGICO:
            if(a != TIPO_LOGICO) {
                report_error<incorrect_type>(a_loc, a, TIPO_LOGICO);
                ok = false;
            }
            if(b != TIPO_LOGICO) {
                if(!ok) panic_ = false; // esse erro também deve ser reportado
                report_error<incorrect_type>(b_loc, b, TIPO_LOGICO);
                ok = false;
            }
            break;
        case tipo::CHECK_EQUAL:
            if(a != b) {
                // O erro é reportado no segundo operando, informando que o
                // tipo esperado é aquele do primeiro operando
                report_error<incorrect_type>(b_loc, b, a);
                ok = false;
            }
            break;
    }
    if(!ok) return false; // erro de tipos

    // Determinação do tipo do resultado
    tipo::Result res = operator_res(op);
    switch(res) {
        case tipo::RES_NUMERICO:
            tipo = (a == TIPO_REAL || b == TIPO_REAL) ?
                TIPO_REAL : TIPO_INTEIRO;
            break;
        case tipo::RES_INTEIRO:
            tipo = TIPO_INTEIRO;
            break;
        case tipo::RES_REAL:
            tipo = TIPO_REAL;
            break;
        case tipo::RES_LOGICO:
            tipo = TIPO_LOGICO;
            break;
    }
    return true; // deu tudo certo ;)
}
