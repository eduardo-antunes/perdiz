#include "ast.h"
#include "symbols.h"
#include "tipos.h"
#include "tokens.h"

#include <vector>
#include <memory>
#include <cassert>
using std::vector;
using std::unique_ptr;
using std::make_unique;

#include "parser.h"
#include "diagnostics/parser.h"
using namespace parse_diag;

// Processa uma estrutura de repetição 'enquanto'
unique_ptr<Stmt> Parser::enquanto() {
    Tipo_primitivo cond_t;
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
    unique_ptr<Stmt> para = nullptr;
    switch(current_tok_.tipo) {
        case TOK_DE:
            advance_token(); // consome 'de'
            para = para_pascal(id_loc, name);
            break;
        case TOK_EQUAL:
            advance_token(); // consome '='
            para = para_regular(id_loc, name);
            break;
        default:
            report_syntax<unexpected_token>(current_tok_, vector{ TOK_DE, TOK_EQUAL });
    }
    if(!ok) return nullptr;
    return para;
}

// Laço para estilo C ("regular"). É a forma mais flexível e genérica desse
// tipo de laço, mas não é a mais intuitiva para laços puramente numéricos
std::unique_ptr<ParaRegular> Parser::para_regular(Loc id_loc, Str name) {
    bool ok = true;

    Tipo_primitivo tipo_expr;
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
    table_->add(controle, name, tipo_expr);

    if(current_tok_.tipo != TOK_COMMA) {
        report_syntax<unexpected_token>(current_tok_, TOK_COMMA);
        return nullptr;
    }
    advance_token(); // consome ','

    // A condição deve necessariamente ser uma expressão do tipo lógico. Deveria
    // também envolver a variável de controle, provavelmente
    Tipo_primitivo tipo_cond;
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
    return make_unique<ParaRegular>(controle, std::move(expr), std::move(cond),
            std::move(post), std::move(body));
}

// Laço para estilo Pascal. Limitado a laços puramente numéricos, mas com uma
// sintaxe altamente compreensível; bom principalmente para iniciantes
std::unique_ptr<ParaPascal> Parser::para_pascal(Loc id_loc, Str name) {
    bool ok = true;

    Tipo_primitivo tipo_start;
    Loc loc = current_tok_.loc;
    auto start_expr = expression(tipo_start);
    if(start_expr == nullptr) return nullptr;
    loc.extend_to(current_tok_.loc);
    if(tipo_start != TIPO_INTEIRO) {
        // No momento, eu acredito que só faça sentido utilizar uma variável de
        // controle com tipo inteiro. Mas isso pode muito bem vir a mudar
        report<unexpected_type>(loc, tipo_start, TIPO_INTEIRO);
        ok = false;
    }
    // A variável de controle é criada dentro de um novo escopo definido para
    // a estrutura 'para', e que é válido na condição e pós-instrução também
    names_.init_scope();
    Symbol_id controle = names_.declare_name(name);
    table_->add(controle, name, tipo_start);

    if(current_tok_.tipo != TOK_ATE) {
        report_syntax<unexpected_token>(current_tok_, TOK_ATE);
        return nullptr;
    }
    advance_token(); // consome 'até'

    // Aqui, em vez de uma condição, espera-se um valor de parada, que deve ser
    // obrigatoriamente do tipo inteiro
    Tipo_primitivo tipo_stop;
    loc = current_tok_.loc;
    auto stop_expr = expression(tipo_stop);
    if(stop_expr == nullptr) return nullptr;
    loc.extend_to(current_tok_.loc);
    if(tipo_stop != TIPO_INTEIRO) {
        report<unexpected_type>(loc, tipo_stop, TIPO_INTEIRO);
        ok = false;
    }

    // Opcionalmente, pode-se ter um passo aqui
    std::unique_ptr<Expr> passo = nullptr;
    if(current_tok_.tipo == TOK_PASSO) {
        // Passo foi fornecido e deve ser uma expressão do tipo inteiro
        advance_token(); // consome 'passo'
        Tipo_primitivo tipo_passo;
        loc = current_tok_.loc;
        passo = expression(tipo_passo);
        if(passo == nullptr) return nullptr;
        loc.extend_to(current_tok_.loc);
        if(tipo_passo != TIPO_INTEIRO) {
            report<unexpected_type>(loc, tipo_passo, TIPO_INTEIRO);
            ok = false;
        }
    } else {
        // Passo padrão é simplesmente 1
        passo = make_unique<Int_expr>(1);
    }

    // O bloco não define um escopo porque seu escopo já foi previamente definido
    auto body = block(false);
    if(body == nullptr) return nullptr;
    names_.del_scope();

    if(!ok) return nullptr;
    return make_unique<ParaPascal>(controle, std::move(start_expr),
            std::move(stop_expr), std::move(passo), std::move(body));
}
