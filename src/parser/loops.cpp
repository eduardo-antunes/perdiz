#include "ast.h"
#include "symbols.h"
#include "tipos.h"
#include "tokens.h"

#include <memory>
#include <cassert>
using std::unique_ptr;
using std::make_unique;

#include "parser.h"
#include "diagnostics/parser.h"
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
        report<unique_err>(loc, "condição ausente no 'enquanto'");
        ok = false;
    } else {
        // Processa a condição
        loc = current_tok_.loc;
        cond = expression(cond_t);
        if(cond == nullptr) ok = false;
        loc.extend_to(current_tok_.loc);

        // O tipo da condição deve sempre ser lógico
        if(ok && cond_t != TIPO_LOGICO) {
            report<unexpected_type>(loc, cond_t, TIPO_LOGICO);
            ok = false;
        }
    }
    auto body = block();
    if(body == nullptr || !ok) return nullptr;
    return make_unique<Enquanto>(std::move(cond), std::move(body));
}

// Processa uma estrutura de repetição 'para'. Como há três variantes, esse é
// na verdade apenas o dispatcher de três métodos diferentes
unique_ptr<Stmt> Parser::para() {
    bool ok = true;
    advance_token(); // consome 'para'
    if(current_tok_.tipo == TOK_CADA)
        assert(false && "[?] 'para cada' ainda não foi implementado!");

    // Processando a variável de controle
    Loc id_loc = current_tok_.loc;
    switch(current_tok_.tipo) {
        case TOK_CONST:
            report<unique_err>(id_loc, "uma constante não pode ser"
                    " usada como variável de controle em um laço 'para'");
            ok = false;
            break;
        case TOK_IDENT: // é isso que a gente espera
            break;
        default:
            report_syntax<unexpected_token>(current_tok_, TOK_IDENT);
            return nullptr; // acho que é de boa fazer isso
    }
    Str name = intern_token();
    advance_token(); // consome identificador

    // A variante do laço para depende agora do próximo token
    unique_ptr<Para> para = nullptr;
    switch(current_tok_.tipo) {
        // NOTA o para estilo Pascal ainda não é suportado
        case TOK_EQUAL:
            advance_token(); // consome '='
            para = /*atividade*/ para_normal(id_loc, name);
            break;
        default:
            report_syntax<unexpected_token>(current_tok_, TOK_COMMA);
    }
    if(!ok) return nullptr;
    return para;
}

std::unique_ptr<Para> Parser::para_normal(Loc id_loc, Str name) {
    bool ok = true;

    Tipo tipo_expr;
    Loc loc = current_tok_.loc;
    auto expr = expression(tipo_expr);
    if(expr == nullptr) return nullptr;
    loc.extend_to(current_tok_.loc);
    if(tipo_expr != TIPO_INTEIRO) {
        // No momento, eu acredito que só faça sentido utilizar uma variável de
        // controle com tipo inteiro. Mas isso pode muito bem vir a mudar
        report<unexpected_type>(loc, tipo_expr, TIPO_INTEIRO);
        ok = false;
    }
    // A variável de controle é criada dentro de um novo escopo definido para
    // a estrutura 'para', e que é válido na condição e pós-instrução também
    names_.init_scope();
    Symbol_id controle = names_.declare_name(name);
    table_->add(name, tipo_expr);

    if(current_tok_.tipo != TOK_COMMA) {
        report_syntax<unexpected_token>(current_tok_, TOK_COMMA);
        return nullptr;
    }
    advance_token(); // consome ','

    // A condição deve necessariamente ser uma expressão do tipo lógico. Deveria
    // também envolver a variável de controle, provavelmente
    Tipo tipo_cond;
    loc = current_tok_.loc;
    auto cond = expression(tipo_cond);
    if(cond == nullptr) return nullptr;
    loc.extend_to(current_tok_.loc);
    if(tipo_cond != TIPO_LOGICO) {
        report<unexpected_type>(loc, tipo_cond, TIPO_LOGICO);
        ok = false;
    }

    if(current_tok_.tipo != TOK_COMMA) {
        report_syntax<unexpected_token>(current_tok_, TOK_COMMA);
        return nullptr;
    }
    advance_token(); // consome ','

    // A pós-instrução deve, no momento, ser uma atribuição, e também
    // provavelmente deveria envolver a variável de controle
    if(current_tok_.tipo != TOK_IDENT && current_tok_.tipo != TOK_CONST) {
        report_syntax<unexpected_element>(current_tok_, "uma atribuição");
        return nullptr;
    }
    auto post = atrib();
    if(post == nullptr) return nullptr;

    // O bloco não define um escopo porque seu escopo já foi previamente definido
    auto body = block(false);
    if(body == nullptr) return nullptr;
    names_.del_scope();

    if(!ok) return nullptr;
    return make_unique<Para>(controle, std::move(expr), std::move(cond),
            std::move(post), std::move(body));
}
