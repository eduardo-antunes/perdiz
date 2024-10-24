#include "ast.h"
#include "symbols.h"
#include "tipos.h"
#include "tokens.h"

#include <vector>
#include <memory>
using std::vector;
using std::unique_ptr;
using std::make_unique;

#include "parser.h"
using namespace parse_diag;

// Processa uma estrutura de repetição 'enquanto'
unique_ptr<Stmt> Parser::enquanto() {
    Tipo cond_t;
    bool ok = true;
    unique_ptr<Expr> cond = nullptr;

    Loc loc = current_tok_.loc;
    advance_token(); // consome 'enquanto'
    // Produção de erro: condição ausente
    if(current_tok_.tipo == TOK_OPEN_CURLY) {
        loc.extend_to(current_tok_.loc);
        report_error<unique_err>(loc, "condição ausente no 'enquanto'");
        ok = false;
    } else {
        // Processa a condição
        loc = current_tok_.loc;
        cond = expression(cond_t);
        if(cond == nullptr) ok = false;
        loc.extend_to(current_tok_.loc);

        // O tipo da condição deve sempre ser lógico
        if(ok && cond_t != TIPO_LOGICO) {
            report_error<incorrect_type>(loc, cond_t, TIPO_LOGICO);
            ok = false;
        }
    }
    auto body = block();
    if(body == nullptr || !ok) return nullptr;
    return make_unique<Enquanto>(std::move(cond), std::move(body));
}

// Processa uma estrutura condicional 'se-senão'
std::unique_ptr<Stmt> Parser::se() {
    Tipo cond_t;
    bool ok = true;
    unique_ptr<Expr> cond = nullptr;
    unique_ptr<Stmt> else_body = nullptr;

    Loc loc = current_tok_.loc;
    advance_token(); // consome palavra-chave 'se'
    // Produção de erro: condição ausente
    if(current_tok_.tipo == TOK_OPEN_CURLY) {
        loc.extend_to(current_tok_.loc);
        report_error<unique_err>(loc, "condição ausente no 'se'");
        ok = false;
    } else {
        // Processa a condição
        loc = current_tok_.loc;
        cond = expression(cond_t);
        if(cond == nullptr) ok = false;
        loc.extend_to(current_tok_.loc);

        // O tipo da condição deve ser sempre lógico
        if(ok && cond_t != TIPO_LOGICO) {
            report_error<incorrect_type>(loc, cond_t, TIPO_LOGICO);
            ok = false;
        }
    }
    auto body = block();
    if(body == nullptr) ok = false;
    sync(); // pode ser que um erro tenha ocorrido no corpo
    // Se não houver uma cláusula senão, esse é o fim
    if(current_tok_.tipo != TOK_SENAO) {
        if(!ok) return nullptr;
        return make_unique<Se>(std::move(cond), std::move(body), nullptr);
    }

    advance_token(); // consome 'senão'
    // Duas possibilidades: senão simples ou senão se
    switch(current_tok_.tipo) {
        case TOK_OPEN_CURLY:
            // Senão simples, seguido por um bloco
            else_body = block();
            break;
        case TOK_SE:
            // Senão se (recursividade, yes!)
            else_body = se();
            break;
        default:
            report_error<unexpected_token2>(current_tok_,
                    "um bloco ou um 'se' seguido por uma condição");
            return nullptr;
    }
    if(else_body == nullptr || !ok) return nullptr;
    return make_unique<Se>(std::move(cond), std::move(body),
            std::move(else_body));
}

/*
// Processa um caso em uma estrutura de escolha-caso
std::unique_ptr<Caso> Parser::caso(Tipo control_t) {
    Tipo t;
    switch(current_tok_) {
        case TOK_CASO: {
            advance_token(); // consome 'caso'
            Loc loc = scan_.loc();
            auto cond = expression(t);
            if(cond == nullptr) {
                // Lida com o caso específico de um caso com uma condição vazia
                if(current_tok_ == TOK_OPEN_PAREN) advance_token();
                return nullptr;
            }
            if(t != control_t) {
                auto msg = format("esperava condição do tipo {}, obtive {}",
                        tipo_text(control_t), tipo_text(t));
                report_error(msg, loc);
                return nullptr;
            }
            if(current_tok_ != TOK_OPEN_CURLY)
                // Caso vazio com fallthrough, como em C#
                return make_unique<Caso>(std::move(cond), nullptr);
            auto body = block();
            if(body == nullptr) return nullptr;
            return make_unique<Caso>(std::move(cond), std::move(body));
        }
        case TOK_PADRAO: {
            advance_token();
            if(current_tok_ != TOK_OPEN_CURLY)
                // Não faz realmente sentido declarar um caso padrão vazio,
                // mas eu não vejo porque reportar isso como um erro
                return make_unique<Caso>(nullptr, nullptr);
            auto body = block();
            if(body == nullptr) return nullptr;
            return make_unique<Caso>(nullptr, std::move(body));
        }
        default:
            report_unexpected(TOK_CASO);
    }
    return nullptr;
}

// Processa uma estrutura escolha-caso
std::unique_ptr<Stmt> Parser::escolha() {
    advance_token(); // consome 'escolha'
    // Sim, esse código foi repetido da expressão primária. Também não gostei,
    // mas vai ser assim temporariamente
    Symbol_id ctrl = NO_SYMBOL;
    Tipo ctrl_t = TIPO_LOGICO;
    if(current_tok_ == TOK_IDENT || current_tok_ == TOK_CONST) {
        Str name = intern_token();
        ctrl = ns_.resolve(name);
        if(ctrl == NO_SYMBOL) {
            report_sym("de controle desconhecida");
            return nullptr;
        }
        ctrl_t = (*table_)[ctrl].tipo;
        advance_token();
    }
    if(current_tok_ != TOK_OPEN_CURLY) {
        report_unexpected(TOK_OPEN_CURLY);
        return nullptr;
    }
    advance_token(); // consome '}'
    vector<unique_ptr<Caso>> casos;
    while(current_tok_ != TOK_CLOSE_CURLY && current_tok_ != TOK_END) {
        sync();
        auto c = caso(ctrl_t);
        if(c == nullptr) continue;
        casos.push_back(std::move(c));
    }
    if(current_tok_ != TOK_CLOSE_CURLY) {
        report_unexpected(TOK_CLOSE_CURLY);
        return nullptr;
    }
    advance_token(); // consome '}'
    return make_unique<Escolha>(ctrl, std::move(casos));
}
*/

// Processa uma declaração de variável ou constante. Introduz um novo
// símbolo no escopo atual, o que se reflete na tabela
unique_ptr<Stmt> Parser::seja() {
    bool is_const = false;
    advance_token(); // consome 'seja'
    switch(current_tok_.tipo) {
        case TOK_CONST:
            is_const = true;
            break;
        case TOK_IDENT:
            break;
        default:
            report_error<unexpected_token>(current_tok_,
                    vector{ TOK_IDENT, TOK_CONST });
            return nullptr;
    }
    Str name = intern_token();
    Symbol_id sym = names_.resolve_local(name);
    if(sym != NO_SYMBOL) {
        report_error<redeclaration>(current_tok_.loc, scan_.peek_text(), is_const);
        return nullptr;
    }
    advance_token(); // consome identificador

    Tipo tipo_anotado = TIPO_AUSENTE;
    if(current_tok_.tipo == TOK_TIPO) {
        tipo_anotado = static_cast<Tipo>(scan_.last_int());
        advance_token(); // consome a anotação de tipo
    }
    if(current_tok_.tipo != TOK_EQUAL) {
        report_error<unexpected_token>(current_tok_, TOK_EQUAL);
        return nullptr;
    }
    advance_token(); // consome '='

    Tipo t;
    auto expr = expression(t);
    if(expr == nullptr) return nullptr;
    if(tipo_anotado != TIPO_AUSENTE && t != tipo_anotado) {
        // Erro de tipo: anotação não bate com o tipo real
        report_error<incorrect_type>(current_tok_.loc, t, tipo_anotado);
        return nullptr;
    }

    // O símbolo declarado deve ser inserido no namespace e na tabela. NOTA:
    // há aqui a suposição de que o símbolo dessa declaração é o sucessor do
    // da última declaração. Cabe à implementação do namespace manter esse
    // padrão sempre
    sym = names_.declare_name(name);
    table_->add(name, t);
    return make_unique<Seja_decl>(sym, std::move(expr));
}

// Processa uma atribuição simples
unique_ptr<Stmt> Parser::atrib() {
    Str name = intern_token();
    if(current_tok_.tipo == TOK_CONST) {
        report_error<change_const>(current_tok_.loc, scan_.peek_text());
        return nullptr;
    }
    Symbol_id sym = names_.resolve(name);
    if(sym == NO_SYMBOL) {
        report_error<undefined_ref>(current_tok_.loc, scan_.peek_text(), false);
        return nullptr;
    }
    Tipo tipo = table_->get_tipo(sym);

    advance_token(); // consome identificador
    if(current_tok_.tipo != TOK_EQUAL) {
        report_error<unexpected_token>(current_tok_, TOK_EQUAL);
        return nullptr;
    }
    advance_token(); // consome '='

    Tipo t;
    Loc loc = current_tok_.loc;
    auto expr = expression(t);
    if(expr == nullptr) return nullptr;
    loc.extend_to(current_tok_.loc);

    if(t != tipo) {
        report_error<incorrect_type>(loc, t, tipo);
        return nullptr;
    }

    return make_unique<Atrib>(sym, std::move(expr));
}
// Processa uma instrução qualquer
unique_ptr<Stmt> Parser::stmt() {
    unique_ptr<Stmt> ret = nullptr;
    switch(current_tok_.tipo) {
        case TOK_ENQUANTO:
            ret = enquanto();
            break;
        /*
        case TOK_ESCOLHA:
            ret = escolha();
            break;
        */
        case TOK_SE:
            ret = se();
            break;
        case TOK_OPEN_CURLY:
            // Blocos de instruções se iniciam com '}'
            ret = block();
            break;
        case TOK_SEJA:
            ret = seja();
            break;
        case TOK_IDENT:
        case TOK_CONST:
            ret = atrib();
            break;
        default:
            report_error<unexpected_token>(current_tok_,
                    vector{ TOK_ENQUANTO, TOK_SE, TOK_OPEN_CURLY, TOK_SEJA,
                        TOK_IDENT, TOK_CONST });
    }
    // Ponto-e-vírgula é opcional e ignorado ao final de toda instrução
    while(current_tok_.tipo == TOK_SEMI)
        advance_token(); // consome ';'
    return ret;
}

// Processa uma sequência de instruções. Para caso encontre uma chave
// fechada (para blocos delimitadas por {}) ou o final do arquivo
unique_ptr<Block> Parser::statements() {
    vector<unique_ptr<Stmt>> statements;
    while(current_tok_.tipo != TOK_CLOSE_CURLY
            && current_tok_.tipo != TOK_END) {
        auto node = stmt();
        if(node != nullptr)
            statements.push_back(std::move(node));
        sync();
    }
    return make_unique<Block>(std::move(statements));
}

// Processa um bloco de instruções, delimitado por {}
unique_ptr<Block> Parser::block() {
    Loc open_curly = current_tok_.loc;
    advance_token(); // consome '{'

    // Um bloco de instruções define um escopo local
    names_.init_scope();
    auto contents = statements();
    names_.del_scope();

    if(current_tok_.tipo != TOK_CLOSE_CURLY) {
        report_error<unique_err>(open_curly, "chave aberta não foi fechada");
        return nullptr;
    }
    advance_token(); // consome '}'
    return contents;
}
