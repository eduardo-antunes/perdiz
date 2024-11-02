#include "ast.h"
#include "tipos.h"
#include "tokens.h"

#include <memory>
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

