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

#include "parser.h"
#include "diagnostics/parser.h"
using namespace parse_diag;

// Processa uma expressão completa
unique_ptr<Expr> Parser::expression(Ty &res) {
    return binary_expr(res);
}

// Expressões primárias: literais, identificadores e parênteses
unique_ptr<Expr> Parser::primary_expr(Ty &tipo) {
    Loc open;
    bool is_const = false;
    Symbol_id sym;
    Str name;

    tipo = TIPO_INVALIDO; // inicialmente, não se sabe o tipo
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
                report<undefined_ref>(current_tok_.loc,
                        name, is_const);
                tipo = TIPO_INVALIDO;
            } else {
                tipo = table_->get_tipo(sym);
            }
            expr = make_unique<Sym_expr>(sym);
            break;

        // Expressão entre parênteses
        case TOK_OPEN_PAREN:
            open = current_tok_.loc;
            advance_token(); // consome '('
            expr = expression(tipo);
            if(current_tok_.tipo != TOK_CLOSE_PAREN) {
                report_syntax<unique_err>(open,
                        "parêntese aberto não foi fechado");
                return nullptr;
            }
            break;

        // Literal vetorial
        case TOK_OPEN_SQUARE:
            open = current_tok_.loc;
            advance_token(); // consome '['
            expr = vec_expr(tipo);
            if(current_tok_.tipo != TOK_CLOSE_SQUARE) {
                report_syntax<unique_err>(open,
                        "colchete aberto não foi fechado");
                return nullptr;
            }
            break;

        default:
            // Erro: não foi encontrado um valor ou expressão entre parênteses!
            report_syntax<unexpected_element>(current_tok_,
                    "um valor ou expressão entre parênteses");
            return nullptr;

    }
    assert(expr != nullptr && "[?] Faltou inicializar o valor de retorno");
    advance_token(); // consumimos o token aceito
    return expr;
}

unique_ptr<Expr> Parser::vec_expr(Ty &tipo) {
    Loc item_loc;
    bool first = true;
    Ty tipo_esperado, tipo_atual;
    vector<unique_ptr<Expr>> vec;
    while(current_tok_.tipo != TOK_CLOSE_SQUARE
            && current_tok_.tipo != TOK_END) {
        // Todo elemento após o primeiro deve ser precedido por uma vírgula
        if(!first && current_tok_.tipo != TOK_COMMA) {
            report_syntax<unexpected_token>(current_tok_, TOK_COMMA);
            return nullptr;
        }
        if(!first) advance_token(); // consome ','

        item_loc = current_tok_.loc;
        unique_ptr<Expr> item = expression(first ? tipo_esperado : tipo_atual);
        item_loc.extend_to(current_tok_.loc);

        if(!first && tipo_atual != tipo_esperado)
            report<unexpected_type>(item_loc, tipo_atual, tipo_esperado);
        if(first) first = false;
        vec.push_back(std::move(item));
    }
    tipo = tipos_->get_vec(vec.size(), tipo_esperado);
    return make_unique<Vec_expr>(std::move(vec));
}

// Expressões unárias: negação lógica e aritmética
unique_ptr<Expr> Parser::unary_expr(Ty &tipo) {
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
                report<unexpected_type>(loc, tipo,
                        vector{ (Ty) TIPO_REAL, (Ty) TIPO_INTEIRO });
                return nullptr;
            }
            break;
        case UNOP_NEG:
            if(tipo != TIPO_LOGICO) {
                report<unexpected_type>(loc, tipo, TIPO_LOGICO);
                return nullptr;
            }
        default:
            // nunca vai acontecer
            break;
    }
    return make_unique<Unary_expr>(op, std::move(rhs));
}

// Expressões binárias
unique_ptr<Expr> Parser::binary_expr(Ty &tipo) {
    Loc loc = current_tok_.loc;
    auto lhs = unary_expr(tipo);
    if(lhs == nullptr) return nullptr;
    loc.extend_to(current_tok_.loc);

    // Precedência mínima nesse ponto é a mais baixa possível
    return binary_rhs(0, std::move(lhs), loc, tipo);
}

// Determina o tipo do resultado de uma expressão binária
static Ty tipo_resultado(Ty lhs, Operator op, Ty rhs) {
    Ty tipo;
    tipo::Result res = operator_res(op);
    switch(res) {
        case tipo::RES_NUMERICO:
            // O tipo real tem "prioridade" sobre o inteiro
            tipo = (lhs == TIPO_REAL || rhs == TIPO_REAL) ?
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
    return tipo;
}

// Lado direito de expressões binárias com uma certa precedência
unique_ptr<Expr> Parser::binary_rhs(int min_precedence, unique_ptr<Expr> lhs,
        Loc lhs_loc, Ty &tipo) {
    // Série de pares (op, expr), onde op é um operador binário e expr é uma
    // expressão unária; consome apenas operadores com precedência acima
    // do mínimo fornecido
    Ty lhs_t = tipo, rhs_t;
    while(true) {
        auto [op, prec] = binop(current_tok_.tipo);
        if(prec < min_precedence) return lhs; // acabamos
        advance_token();

        Loc rhs_loc = current_tok_.loc;
        auto rhs = unary_expr(rhs_t);
        if(rhs == nullptr) return nullptr;
        rhs_loc.extend_to(current_tok_.loc);

        // Devemos agora observar a precedência do próximo operador para
        // saber onde a expressão unária que acabamos de processar se
        // encaixa. Esse é o coração do algoritmo
        auto [_, next_prec] = binop(current_tok_.tipo);
        if(prec < next_prec) {
            rhs = binary_rhs(prec + 1, std::move(rhs), rhs_loc, rhs_t);
            if(rhs == nullptr) return nullptr;
        }
        // Verificação de tipos e determinação do tipo do resultado
        bool correct_typewise = check_tipos(lhs_t, lhs_loc, op,
                rhs_t, rhs_loc);
        if(!correct_typewise) return nullptr;
        tipo = tipo_resultado(lhs_t, op, rhs_t);

        // Finalização do algoritmo
        lhs = make_unique<Bin_expr>(op, std::move(lhs), std::move(rhs));
        lhs_t = tipo;
    }
}

// Verifica os tipos dos operandos de uma expressão binária
bool Parser::check_tipos(Ty lhs, Loc lhs_loc, Operator op,
        Ty rhs, Loc rhs_loc) {
    // O tipo inválido sinaliza a ocorrência de um erro anterior e "desliga"
    // a verificação de tipos
    if(lhs == TIPO_INVALIDO || rhs  == TIPO_INVALIDO)
        return true;

    bool ok = true;
    tipo::Checking c = operator_check(op);
    switch(c) {
        case tipo::CHECK_NUMERICO:
            if(lhs != TIPO_INTEIRO && lhs != TIPO_REAL) {
                report<unexpected_type>(lhs_loc, lhs,
                        vector{ (Ty) TIPO_INTEIRO, (Ty) TIPO_REAL });
                ok = false;
            }
            if(rhs != TIPO_INTEIRO && rhs != TIPO_REAL) {
                if(!ok) panic_ = false; // esse erro também deve ser reportado
                report<unexpected_type>(rhs_loc, rhs,
                        vector{ (Ty) TIPO_INTEIRO, (Ty) TIPO_REAL });
                ok = false;
            }
            break;
        case tipo::CHECK_LOGICO:
            if(lhs != TIPO_LOGICO) {
                report<unexpected_type>(lhs_loc, lhs, TIPO_LOGICO);
                ok = false;
            }
            if(rhs != TIPO_LOGICO) {
                if(!ok) panic_ = false; // esse erro também deve ser reportado
                report<unexpected_type>(rhs_loc, rhs, TIPO_LOGICO);
                ok = false;
            }
            break;
        case tipo::CHECK_EQUAL:
            if(lhs != rhs) {
                // Comparações de igualdade entre tipos numéricos são
                // permitidas; uma conversão deve ser feita em tempo de execução
                // do operando inteiro para o tipo real
                if((lhs == TIPO_REAL && rhs == TIPO_INTEIRO)
                        || (lhs == TIPO_INTEIRO && rhs == TIPO_REAL))
                    break;

                // O erro é reportado no segundo operando, informando que o
                // tipo esperado é aquele do primeiro operando
                report<unexpected_type>(rhs_loc, rhs, lhs);
                ok = false;
            }
            break;
    }
    return ok;
}
