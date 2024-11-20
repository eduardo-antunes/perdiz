#include "str.h"
#include "tokens.h"
#include "symbols.h"
#include "scanner.h"

#include <memory>
#include <cassert>
using std::make_unique;

#include "parser.h"
#include "diagnostics/core.h"
#include "diagnostics/parser.h"
using namespace parse_diag;

Parser::Parser(const char *source_code, Diagnostics &diags)
    : Doctor(diags)
    , table_(make_unique<Sym_table>())
    , strings_(make_unique<String_repo>())
    , tipos_(make_unique<Ty_repo>())
    , scan_(source_code, *strings_, diags)
    , current_tok_(scan_.get_token()) {}

// Avança para o próximo token, retornando o atual
void Parser::advance_token() {
    // Aqui é um bom lugar para ignorar tokens de erro léxico
    do current_tok_ = scan_.get_token();
    while(current_tok_.tipo == TOK_ERROR);
}

// Internaliza o token do texto atual; utilizado no processo de resolução
Str Parser::intern_token() {
    assert((current_tok_.tipo == TOK_IDENT || current_tok_.tipo == TOK_CONST)
            && "[?] Tentativa de internalizar algo que não é um identificador");
    Str name = strings_->get(scan_.peek_text());
    return name;
}

// Sincronizar o parser significa garantir que o seu estado estará consistente
// mesmo que um erro tenha ocorrido. Isso é feito descartando tokens até o
// próximo "ponto de sincronização" (um token que indique o começo ou o fim de
// uma nova instrução ou conjunto de instruções) caso o parser esteja em pânico.
// A ideia disso é previnir o problema da cascata de erros
void Parser::sync() {
    if(!panic_) return;
    // Avançamos pelo menos um token incondicionalmente, para evitar
    // travamentos aqui
    advance_token();
    bool ok = false;
    while(!ok) {
        switch(current_tok_.tipo) {
            // A escolha adequada dos pontos de sincronização é essencial
            case TOK_SE:
            case TOK_SEJA:
            case TOK_PARA:
            case TOK_ENQUANTO:
            case TOK_ESCOLHA:
            case TOK_OPEN_CURLY:
            case TOK_CLOSE_CURLY:
            // case TOK_CONST:
            // case TOK_IDENT:
            case TOK_END:
                ok = true;
                break;
            default: advance_token();
        }
    }
    panic_ = false;
}

// Processa um programa completo
std::unique_ptr<AST_node> Parser::parse_program() {
    auto prog = statements();
    if(current_tok_.tipo != TOK_END) {
        report<unexpected_token>(current_tok_, TOK_END);
        return nullptr;
    }
    if(prog->statements.size() == 0) return nullptr;
    return prog;
}
