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

// Processa uma anotação de tipo
std::unique_ptr<Tipo> Parser::type_annotation() {
    // No momento, uma anotação é parecida com uma expressão unária onde o
    // operador [n] define a dimensão do tipo vetor
    vector<int> lens;
    unique_ptr<Tipo> final = nullptr;
    while(current_tok_.tipo == TOK_OPEN_SQUARE) {
        advance_token(); // consome '['
        // Espera-se que haja um literal inteiro entre os colchetes
        if(current_tok_.tipo != TOK_INTEIRO) {
            report_syntax<unexpected_token>(current_tok_, TOK_INTEIRO);
            return nullptr;
        }
        int n = scan_.last_int();
        advance_token(); // consome inteiro
        if(current_tok_.tipo != TOK_CLOSE_SQUARE) {
            report_syntax<unexpected_token>(current_tok_, TOK_CLOSE_SQUARE);
            return nullptr;
        }
        advance_token(); // consome ']'
        lens.push_back(n);
    }
    if(current_tok_.tipo != TOK_TIPO) {
        report_syntax<unexpected_token>(current_tok_, TOK_TIPO);
        return nullptr;
    }
    Tipo_primitivo t = static_cast<Tipo_primitivo>(scan_.last_int());
    advance_token(); // consome tipo primitivo

    // Cria a representação final
    final = make_unique<Tipo_simples>(t);
    while(lens.size() > 0) {
        int n = lens.back();
        lens.pop_back();
        final = make_unique<Tipo_vetor>(n, std::move(final));
    }
    return final;
}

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

    Tipo_primitivo tipo_anotado = TIPO_INVALIDO;
    if(current_tok_.tipo == TOK_TIPO) {
        tipo_anotado = static_cast<Tipo_primitivo>(scan_.last_int());
        advance_token(); // consome a anotação de tipo
    }
    if(current_tok_.tipo != TOK_EQUAL) {
        report_syntax<unexpected_token>(current_tok_, TOK_EQUAL);
        return nullptr;
    }
    advance_token(); // consome '='

    Tipo_primitivo t;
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
    table_->add(sym, name, t);
    return make_unique<Seja_decl>(sym, std::move(expr));
}
