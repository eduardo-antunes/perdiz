#include "parser.h"
#include "tokens.h"

#include <string_view>
using std::string_view;

#include <fmt/core.h>
using fmt::print;
using fmt::format;

// Método principal para a comunicação de erros ao usuário. Reporta um erro
// em uma posição específica com uma mensagem
void Parser::report_error(string_view message, Loc loc) {
    if (panic_) return; // em modo de pânico, erros são ignorados
    print(stderr, "[!] Erro na linha {}, coluna {}: {}\n",
            loc.line, loc.col, message);
    panic_ = true; // entra em pânico
    had_error_ = true;
}

// Reporta um erro relativo ao token atual
void Parser::report_error(string_view message) {
    report_error(message, scan_.loc());
}

// Reporta um erro de token inesperado relativo ao token atual em situações
// onde esperava-se uma certa categoria de token, descrita na mensagem
void Parser::report_unexpected(string_view message) {
    if (panic_) return;
    report_unexpected();
    print(stderr, "[?] Esperava {} nessa posição\n", message);
}

// Reporta um erro de token inesperado relativo ao token atual em situações
// onde esperava-se um token específico
void Parser::report_unexpected(Token expected) {
    report_unexpected(token_text[expected]);
}

// Reporta um erro de token inesperado relativo ao token atual. Esse é um
// tipo de erro bastante frequente
void Parser::report_unexpected() {
    switch(current_tok_) {
        case TOK_END:
            report_error("final inesperado do código-fonte");
            break;
        case TOK_ERR_TEXTO_ABERTO:
            report_error("texto aberto não foi fechado");
            break;
        default:
            auto msg = format("símbolo inesperado '{}'", scan_.peek_text());
            report_error(msg);
    }
}

// Reporta um erro relativo a um símbolo (variável/constante)
void Parser::report_sym(string_view reason) {
    const char *h;
    switch(current_tok_) {
        case TOK_IDENT: h = "variável"; break;
        case TOK_CONST: h = "constante"; break;
        default: h = "???";
    }
    auto message = format("{} '{}' {}", h, scan_.peek_text(), reason);
    report_error(message);
}
