#include "ast.h"
#include "tipos.h"
#include "symbols.h"
#include "tokens.h"

#include <vector>
#include <memory>
using std::vector;
using std::unique_ptr;
using std::make_unique;

#include "parser.h"
#include "diagnostics/parser.h"
using namespace parse_diag;

// Processa uma declaração de variável ou constante. Introduz um novo
// símbolo no escopo atual, o que se reflete na tabela
unique_ptr<Stmt> Parser::seja() {
    bool ok = true;
    bool is_const = false;
    advance_token(); // consome 'seja'
    switch(current_tok_.tipo) {
        case TOK_CONST:
            is_const = true;
            break;
        case TOK_IDENT:
            break;
        default:
            report_syntax<unexpected_token>(current_tok_,
                    vector{ TOK_IDENT, TOK_CONST });
            return nullptr;
    }
    Str name = intern_token();
    Symbol_id sym = names_.resolve_local(name);
    if(sym != NO_SYMBOL) {
        report<redeclaration>(current_tok_.loc, scan_.peek_text(), is_const);
        ok = false;
    }
    advance_token(); // consome identificador

    Tipo tipo_anotado = TIPO_INVALIDO;
    if(current_tok_.tipo == TOK_TIPO) {
        tipo_anotado = static_cast<Tipo>(scan_.last_int());
        advance_token(); // consome a anotação de tipo
    }
    if(current_tok_.tipo != TOK_EQUAL) {
        report_syntax<unexpected_token>(current_tok_, TOK_EQUAL);
        return nullptr;
    }
    advance_token(); // consome '='

    Tipo t;
    Loc loc = current_tok_.loc;
    auto expr = expression(t);
    loc.extend_to(current_tok_.loc);
    if(expr == nullptr) return nullptr;
    if(tipo_anotado != TIPO_INVALIDO && t != tipo_anotado) {
        // Erro de tipo: anotação não bate com o tipo real. Para evitar cascatas
        // de erros sem sentido, se a execução tomar esse caminho, uma definição
        // de tipo inválida é criada
        report<unexpected_type>(loc, t, tipo_anotado);
        t = TIPO_INVALIDO;
    }
    if(!ok) return nullptr;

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
    bool ok = true;
    Tipo tipo = TIPO_INVALIDO;

    Loc id_loc = current_tok_.loc;
    bool is_const = (current_tok_.tipo == TOK_CONST);
    std::string_view id = scan_.peek_text();

    Str name = intern_token();
    Symbol_id sym = names_.resolve(name);
    if(sym == NO_SYMBOL) {
        if(ok) report<undefined_ref>(id_loc, id, is_const);
        ok = false;
    } else tipo = table_->get_tipo(sym);

    advance_token(); // consome identificador
    if(current_tok_.tipo != TOK_EQUAL) {
        report_syntax<unexpected_token>(current_tok_, TOK_EQUAL);
        return nullptr;
    }
    advance_token(); // consome '='

    Tipo t;
    Loc loc = current_tok_.loc;
    auto expr = expression(t);
    if(expr == nullptr) return nullptr;
    loc.extend_to(current_tok_.loc);

    if(tipo != TIPO_INVALIDO && t != tipo) {
        report<unexpected_type>(loc, t, tipo);
        ok = false;
    }
    if(is_const) {
        // Esse erro é deixado por último para que sua ocorrência não previna a
        // reportagem dos outros tipos de erros semânticos que podem rolar
        report<change_const>(id_loc, id);
        ok = false;
    }
    if(!ok) return nullptr;
    return make_unique<Atrib>(sym, std::move(expr));
}
// Processa uma instrução qualquer
unique_ptr<Stmt> Parser::stmt() {
    unique_ptr<Stmt> ret = nullptr;
    switch(current_tok_.tipo) {
        case TOK_ENQUANTO:
            ret = enquanto();
            break;
        case TOK_ESCOLHA:
            ret = escolha();
            break;
        case TOK_PARA:
            ret = para();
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
            report_syntax<unexpected_element>(current_tok_,
                    "uma instrução qualquer");
    }
    // Ponto-e-vírgula é opcional e ignorado ao final de toda instrução
    while(current_tok_.tipo == TOK_SEMI)
        advance_token(); // consome ';'
    return ret;
}

// Processa uma sequência de instruções. Para caso encontre uma chave
// fechada (para blocos delimitadas por {}) ou o final do arquivo
unique_ptr<Block> Parser::statements(bool end_curly) {
    vector<unique_ptr<Stmt>> statements;
    while(current_tok_.tipo != TOK_END) {
        if(end_curly && current_tok_.tipo == TOK_CLOSE_CURLY) break;
        auto node = stmt();
        if(node != nullptr)
            statements.push_back(std::move(node));
        sync();
    }
    return make_unique<Block>(std::move(statements));
}

// Processa um bloco de instruções, delimitado por {}
unique_ptr<Block> Parser::block(bool def_scope) {
    Loc open_curly;
    if(current_tok_.tipo != TOK_OPEN_CURLY) {
        report_syntax<unexpected_token>(current_tok_, TOK_OPEN_CURLY);
        return nullptr;
    }
    if(current_tok_.tipo == TOK_OPEN_CURLY) {
        open_curly = current_tok_.loc;
        advance_token(); // consome '{'
    } else return nullptr;

    // Um bloco de instruções define um escopo local, a não ser que esse escopo
    // já tenha sido definido anteriormente (o que é informado na chamada)
    if(def_scope) names_.init_scope();
    auto contents = statements(true); // termina com '}'
    if(def_scope) names_.del_scope();

    if(current_tok_.tipo != TOK_CLOSE_CURLY) {
        report_syntax<unique_err>(open_curly, "chave aberta não foi fechada");
        return nullptr;
    }
    advance_token(); // consome '}'
    return contents;
}
