#include "ast.h"
#include "parser.h"
#include "symbols.h"
#include "tipos.h"
#include "tokens.h"

#include <vector>
#include <memory>
using std::vector;
using std::unique_ptr;
using std::make_unique;

#include <fmt/core.h>
using fmt::format;

// Processa uma estrutura de repetição 'enquanto'
unique_ptr<Stmt> Parser::enquanto() {
    Tipo cond_t;
    advance_token(); // consome palavra-chave 'enquanto'
    Loc loc = scan_.loc();
    auto cond = expression(cond_t);
    if(cond == nullptr) return nullptr;

    // O tipo da condição deve sempre ser lógico
    if(cond_t != TIPO_LOGICO) {
        auto msg = format("condição da estrutura enquanto deve ser do tipo lógico;"
                " obtive {}", tipo_text(cond_t));
        report_error(msg, loc);
        return nullptr;
    }
    auto body = block();
    if(body == nullptr) return nullptr;
    return make_unique<Enquanto>(std::move(cond), std::move(body));
}

// Processa uma estrutura condicional 'se-senão se-senão'
// Essa estrutura apresenta para o compilador um desafio único: se um erro
// ocorre em um ponto da cadeia de condicionais, isso não pode provocar uma
// cascata. Algumas sincronizações são necessárias
std::unique_ptr<Stmt> Parser::se() {
    Tipo cond_t;
    bool err = false;
    advance_token(); // consome palavra-chave 'se'
    Loc loc = scan_.loc();

    auto cond = expression(cond_t);
    if(cond == nullptr) err = true;
    // O tipo da condição deve sempre ser lógico
    if(cond_t != TIPO_LOGICO) {
        auto msg = format("condição do 'se' deve ser do tipo lógico;"
                " obtive {}", tipo_text(cond_t));
        report_error(msg, loc);
        err = true;
    }
    sync();

    auto body = block();
    if(body == nullptr) err = true;
    // Se não houver uma cláusula senão, esse é o fim
    sync();
    if(current_tok_ != TOK_SENAO)
        return err ? nullptr : make_unique<Se>(std::move(cond),
                std::move(body), nullptr);
    advance_token(); // consome 'senão'

    // A presença de um 'senão' pode ser seguida por um bloco (cláusula senão)
    // ou por uma nova estrutura condicional se (cláusula senão se)
    if(current_tok_ == TOK_OPEN_CURLY) {
        auto else_body = block();
        if(else_body == nullptr) return nullptr;
        return err ? nullptr : make_unique<Se>(std::move(cond),
                std::move(body), std::move(else_body));
    }
    if(current_tok_ == TOK_SE) {
        auto else_body = se();
        if(else_body == nullptr) return nullptr;
        return err ? nullptr : make_unique<Se>(std::move(cond),
                std::move(body), std::move(else_body));
    }
    // Erro: palavra-chave 'senão' seguida por algo inválido
    report_unexpected("um bloco ou condicional");
    return nullptr;
}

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

// Processa uma declaração de variável ou constante. Introduz um novo
// símbolo no escopo atual, o que se reflete na tabela
unique_ptr<Stmt> Parser::seja() {
    advance_token(); // consome 'seja'
    switch(current_tok_) {
        case TOK_IDENT:
        case TOK_CONST:
            break;
        default:
            report_unexpected(TOK_IDENT);
            return nullptr;
    }
    Str name = intern_token();
    Symbol_id sym = ns_.resolve_local(name);
    if(sym != NO_SYMBOL) {
        report_sym("já havia sido declarada nesse escopo");
        return nullptr;
    }
    advance_token(); // consome identificador

    Loc loc = scan_.loc();
    Tipo tipo_anotado = TIPO_AUSENTE;
    if(current_tok_ == TOK_TIPO) {
        tipo_anotado = static_cast<Tipo>(scan_.last_int());
        advance_token(); // consome a anotação de tipo
    }
    if(current_tok_ != TOK_EQUAL) {
        report_unexpected(TOK_EQUAL);
        return nullptr;
    }
    advance_token(); // consome '='

    Tipo t;
    auto expr = expression(t);
    if(expr == nullptr) return nullptr;
    if(tipo_anotado != TIPO_AUSENTE && t != tipo_anotado) {
        // Erro de tipo: anotação não bate com o tipo real
        auto msg = format("esperava tipo {}, obtive {}",
                tipo_text(tipo_anotado), tipo_text(t));
        report_error(msg, loc);
        return nullptr;
    }

    // O símbolo declarado deve ser inserido no namespace e na tabela. NOTA:
    // há aqui a suposição de que o símbolo dessa declaração é o sucessor do
    // da última declaração. Cabe à implementação do namespace manter esse
    // padrão sempre
    sym = ns_.declare_name(name);
    table_->push_back({ name, t });
    return make_unique<Seja_decl>(sym, std::move(expr));
}

// Processa uma atribuição simples
unique_ptr<Stmt> Parser::atrib() {
    Str name = intern_token();
    if(current_tok_ == TOK_CONST) {
        report_sym("não pode ter seu valor alterado");
        return nullptr;
    }
    Symbol_id sym = ns_.resolve(name);
    if(sym == NO_SYMBOL) {
        report_sym("desconhecida");
        return nullptr;
    }
    Tipo tipo = (*table_)[sym].tipo;

    advance_token(); // consome identificador
    if(current_tok_ != TOK_EQUAL) {
        report_unexpected(TOK_EQUAL);
        return nullptr;
    }
    advance_token(); // consome '='

    Tipo t;
    auto expr = expression(t);
    if(expr == nullptr) return nullptr;
    if(t != tipo) {
        auto msg = format("esperava tipo {} na atribuição, obtive {}",
                tipo_text(tipo), tipo_text(t));
        report_error(msg);
        return nullptr;
    }

    return make_unique<Atrib>(sym, std::move(expr));
}
// Processa uma instrução qualquer
unique_ptr<Stmt> Parser::stmt() {
    unique_ptr<Stmt> ret = nullptr;
    switch(current_tok_) {
        case TOK_ENQUANTO:
            ret = enquanto();
            break;
        case TOK_ESCOLHA:
            ret = escolha();
            break;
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
            report_unexpected();
    }
    // Ponto-e-vírgula é opcional e ignorado ao final de toda instrução
    while(current_tok_ == TOK_SEMI)
        advance_token();
    return ret;
}

// Processa uma sequência de instruções. Para caso encontre uma chave
// fechada (para blocos delimitadas por {}) ou o final do arquivo
unique_ptr<Block> Parser::statements() {
    vector<unique_ptr<Stmt>> statements;
    while(current_tok_ != TOK_CLOSE_CURLY
            && current_tok_ != TOK_END) {
        auto node = stmt();
        if(node != nullptr)
            statements.push_back(std::move(node));
        sync();
    }
    return make_unique<Block>(std::move(statements));
}

// Processa um bloco de instruções, delimitado por {}
unique_ptr<Block> Parser::block() {
    Loc loc = scan_.loc();
    advance_token(); // consome '{'

    // Um bloco de instruções define um escopo local
    ns_.init_scope();
    auto contents = statements();
    ns_.del_scope();

    if(current_tok_ != TOK_CLOSE_CURLY) {
        report_error("chave aberta não foi fechada", loc);
        return nullptr;
    }
    advance_token(); // consome '}'
    return contents;
}
